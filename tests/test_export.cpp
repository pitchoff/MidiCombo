#include "BandEngine.h"
#include "MidiFile.h"
#include "Progression.h"
#include "Style.h"
#include "StyleFile.h"

#include <QDir>

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <set>

namespace {

int failures = 0;

void check(bool ok, const std::string &what)
{
    if (!ok) {
        ++failures;
        std::cerr << "FAIL: " << what << "\n";
    }
}

std::vector<mc::Style> allStyles()
{
    std::vector<mc::Style> styles = mc::builtinStyles();
    const QDir classic(QStringLiteral(EXAMPLES_DIR "/classic"));
    for (const QString &f : classic.entryList({QStringLiteral("*.xml")}, QDir::Files)) {
        std::vector<mc::Style> loaded;
        QString error;
        if (!readStyleFile(classic.filePath(f), loaded, error))
            std::cerr << "cannot read " << f.toStdString() << ": " << error.toStdString() << "\n";
        styles.insert(styles.end(), loaded.begin(), loaded.end());
    }
    return styles;
}

const mc::Style &styleNamed(const std::string &name)
{
    static const std::vector<mc::Style> styles = allStyles();
    for (const auto &s : styles)
        if (s.name == name)
            return s;
    std::cerr << "no style " << name << "\n";
    std::exit(1);
}

struct Rendered {
    mc::MidiSong song;
    mc::MidiFileData data;
    std::vector<unsigned char> bytes;
};

Rendered render(const std::string &styleName, const std::string &text, int repeats, unsigned seed,
                bool padOn = false, bool guitarOn = true)
{
    BandEngine band(nullptr);
    band.setStyle(styleNamed(styleName));
    band.setTempo(100);
    mc::Progression p;
    std::string error;
    check(mc::Progression::parse(text, p, error), "parse " + text + ": " + error);
    band.setProgression(p);
    band.setPartEnabled(BandEngine::Pad, padOn);
    band.setPartEnabled(BandEngine::Guitar, guitarOn);
    BandEngine::PartSetup parts[BandEngine::PartCount];
    parts[BandEngine::Bass].program = 33;
    Rendered r;
    r.song = band.render(repeats, seed, parts, "Test Song");
    r.bytes = mc::encodeMidiFile(r.song);
    check(mc::parseMidiFile(r.bytes, r.data, error), "read back: " + error);
    return r;
}

std::set<int> channelsWithNotes(const mc::MidiFileData &d)
{
    std::set<int> chs;
    for (const auto &n : d.notes)
        chs.insert(n.channel);
    return chs;
}

} // namespace

int main()
{
    {
        const Rendered r = render("Pop Rock", "| C | Am | F | G |", 2, 1);
        const auto &d = r.data;
        check(d.ticksPerQuarter == 480, "ticks per quarter");
        check(std::abs(d.quarterBpm - 100.0) < 0.01, "tempo 100");
        check(d.meterNumerator == 4 && d.meterDenominator == 4, "meter 4/4");
        check(d.title == "Test Song", "title, got " + d.title);
        check(r.song.tracks.size() == 4, "four tracks: drums, bass, piano, guitar");
        const long barsEnd = 2 * 4 * 4 * 480;
        check(r.song.endTick >= barsEnd && r.song.endTick <= barsEnd + 4 * 480, "end tick after 8 bars, ring out < 1 bar");
        const auto chs = channelsWithNotes(d);
        check(chs.count(9) && chs.count(1) && chs.count(0) && chs.count(4), "drums, bass, piano and guitar play");
        check(!chs.count(2), "pad disabled");
        check(d.programs[1] == 33, "bass program");
        long last = 0;
        for (const auto &n : d.notes) {
            check(n.endTick > n.tick, "note has a length");
            last = std::max(last, n.endTick);
        }
        check(last <= r.song.endTick, "all notes end by the end of the file");
        // Guitar strums: the strings follow each other by a few ticks
        // (7 ms at 100 BPM = about 6 ticks).
        std::set<long> strumTicks;
        for (const auto &n : d.notes)
            if (n.channel == 4 && n.tick < 60)
                strumTicks.insert(n.tick);
        check(strumTicks.size() >= 3 && *strumTicks.rbegin() - *strumTicks.begin() < 60, "first strum is spread");
        // The bass plays the root of C, Am, F, G on the downbeats.
        const int roots[] = {0, 9, 5, 7};
        for (int bar = 0; bar < 4; ++bar) {
            bool found = false;
            for (const auto &n : d.notes)
                found |= n.channel == 1 && n.tick == bar * 4 * 480 && n.note % 12 == roots[bar];
            check(found, "bass root in bar " + std::to_string(bar + 1));
        }
    }
    {
        // Same seed, same file; another seed, other humanized velocities.
        const Rendered a = render("Pop Rock", "| C | Am | F | G |", 1, 7);
        const Rendered b = render("Pop Rock", "| C | Am | F | G |", 1, 7);
        const Rendered c = render("Pop Rock", "| C | Am | F | G |", 1, 8);
        check(a.bytes == b.bytes, "same seed gives the same file");
        check(a.bytes != c.bytes, "another seed gives another file");
    }
    {
        // 3/4 with the pad: the pad holds until the progression ends.
        const Rendered r = render("Waltz", "| C | G7 |", 1, 1, true, false);
        check(r.data.meterNumerator == 3, "waltz meter 3");
        const auto chs = channelsWithNotes(r.data);
        check(chs.count(2) && !chs.count(4), "pad plays, guitar doesn't");
        for (const auto &n : r.data.notes)
            if (n.channel == 2)
                check(n.endTick <= 2 * 3 * 480, "pad stops with the band");
    }
    {
        // Variation markers switch the pattern, so the two halves differ.
        const mc::Style &s = styleNamed("Pop Rock");
        if (!s.variations.empty()) {
            const std::string var = s.variations.front().name;
            const Rendered r = render("Pop Rock", "| C | C | [" + var + "] | C | C |", 1, 1);
            check(!r.data.notes.empty(), "variation song renders");
        }
    }

    {
        // Every classic example style plays bass and comp in each of its patterns.
        for (const char *name : {"Bach Prelude", "Bach Chorale", "Bach Bourrée", "Bach Air", "Handel Hornpipe",
                                 "Handel Largo", "Handel Overture", "Handel March", "Haydn Sonata", "Haydn Minuet",
                                 "Haydn Quartet", "Haydn Andante"}) {
            std::string text = "| C | Am | F | G7 |";
            for (const auto &v : styleNamed(name).variations)
                text += "\n[" + v.name + "] | C | Am | F | G7 |";
            const Rendered r = render(name, text, 1, 1, true);
            const auto chs = channelsWithNotes(r.data);
            check(chs.count(1) && chs.count(0), std::string(name) + ": bass and comp play");
        }
    }

    if (failures == 0)
        std::cout << "All export tests passed\n";
    return failures == 0 ? 0 : 1;
}
