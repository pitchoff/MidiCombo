#include "Style.h"

#include <algorithm>
#include <cctype>

namespace mc {

namespace {

// General MIDI percussion notes
enum Drum {
    Kick = 36, SideStick = 37, Snare = 38, FloorTom = 41, ClosedHat = 42,
    LowTom = 45, PedalHat = 44, OpenHat = 46, MidTom = 47, HighTom = 50,
    Crash = 49, Ride = 51, RideBell = 53, Cowbell = 56, HighConga = 63, LowConga = 64,
    Shaker = 70,
};

// Patterns may contain whitespace and '|' for readability.
std::string strip(std::string s)
{
    auto isFiller = [](char c) { return std::isspace(static_cast<unsigned char>(c)) || c == '|'; };
    s.erase(std::remove_if(s.begin(), s.end(), isFiller), s.end());
    return s;
}

std::vector<Style> makeStyles()
{
    std::vector<Style> styles;

    {
        Style s;
        s.name = "Pop Rock";
        s.tempo = 112;
        s.drums = {
            {ClosedHat, "XxXx XxXx"},
            {Snare,     "..X. ..X."},
            {Kick,      "X... Xx.."},
        };
        s.fill = {
            {ClosedHat, "XxXx ...."},
            {Snare,     "..x. Xx.."},
            {MidTom,    ".... ..X."},
            {FloorTom,  ".... ...X"},
            {Kick,      "X... X..."},
        };
        s.bass = "R-RR 5-RA";
        s.comp = "C--C --C-";
        s.pianoProgram = 0;
        s.bassProgram = 33;
        s.padProgram = 48;
        s.variations = {{"B",
            {
                {Ride,  "XxXx XxXx"},
                {Snare, "..X. ..X."},
                {Kick,  "X..x X.x."},
            },
            {}, "R-R5 8-5A", "C-c- C-c-", "D-d- D-du"}};
        s.guitar = "D-du -udu";
        s.guitarProgram = 27; // clean electric guitar
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Ballad";
        s.tempo = 72;
        s.stepsPerBeat = 4;
        s.drums = {
            {ClosedHat, "x.o. x.o. x.o. x.o."},
            {SideStick, ".... x... .... x..."},
            {Kick,      "X... .... X.x. ...."},
        };
        s.fill = {
            {ClosedHat, "x.o. x.o. x.o. ...."},
            {SideStick, ".... x... .... ...."},
            {HighTom,   ".... .... .... x.x."},
            {LowTom,    ".... .... .... ..x."},
            {FloorTom,  ".... .... .... ...X"},
            {Kick,      "X... .... X... ...."},
        };
        s.bass = "R--- ---- 5--- --A-";
        s.comp = "1-2- 3-4- 5-4- 3-2-";
        s.pianoProgram = 0;
        s.bassProgram = 33;
        s.padProgram = 89;
        s.padDefault = true;
        s.compVelocity = 70;
        s.variations = {{"B",
            {
                {ClosedHat, "x.o. x.o. x.o. x.o."},
                {SideStick, ".... x... .... x..."},
                {Kick,      "X... ..x. X... ...."},
            },
            {}, "R--- ---5 8--- --A-", "1-3- 5-3- 2-4- 5-4-", "d--- --u- d--- u-u-"}};
        s.guitar = "d--- ---- d--- --u-";
        s.guitarProgram = 25; // steel-string acoustic
        s.guitarVelocity = 66;
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Swing Jazz";
        s.tempo = 140;
        s.bars = 2;
        s.swing = 1.0;
        s.drums = {
            {Ride,     "x.Xx x.Xx | x.Xx x.Xx"},
            {PedalHat, "..x. ..x. | ..x. ..x."},
            {Kick,     "g.g. g.g. | g.g. g.g."},
            {Snare,    ".... .... | ...g ...."},
        };
        s.fill = {
            {Ride,     "x.Xx x..."},
            {PedalHat, "..x. ..x."},
            {Snare,    "..g. x.xX"},
        };
        s.bass = "R-3- 5-A- | R-8- 5-A-";
        s.comp = "C-.c -... | ..C- ...c";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 49;
        s.bassVelocity = 100;
        s.compVelocity = 72;
        s.variations = {{"B", {}, {}, "R-5- 3-A- | R-7- 5-A-", "..C- .c.. | C-.. .c-.", ""}};
        s.guitar = "d.d. d.d. | d.d. d.d.";
        s.guitarProgram = 26; // jazz guitar
        s.guitarVelocity = 62;
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Bossa Nova";
        s.tempo = 130;
        s.bars = 2;
        s.crashNote = 0;
        s.drums = {
            {SideStick, "x..x ..x. | ..x. .x.."},
            {ClosedHat, "xoxo xoxo | xoxo xoxo"},
            {Kick,      "o..o o..o | o..o o..o"},
        };
        s.bass = "R--5 5--R | R--5 5--R";
        s.comp = "c--- ---- | .... ..c-";
        s.guitar = "d-.D -.d. | .D-. d-..";
        s.guitarProgram = 24; // nylon guitar
        s.guitarVelocity = 76;
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 48;
        s.compVelocity = 74;
        s.variations = {{"B",
            {
                {SideStick, "x..x ..x. | .x.. x..."},
                {ClosedHat, "xoxo xoxo | xoxo xoxo"},
                {Kick,      "o..o o..o | o..o o..o"},
            },
            {}, "", "", ".D-. d-.D | -.d- .D.."}};
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Funk";
        s.tempo = 100;
        s.stepsPerBeat = 4;
        s.swing = 0.15;
        s.swingUnit = 16;
        s.drums = {
            {ClosedHat, "Xxox Xxox Xxox Xx.x"},
            {OpenHat,   ".... .... .... ..x."},
            {Snare,     ".... X..g .g.. X..g"},
            {Kick,      "X.x. ...x ..X. ...."},
        };
        s.fill = {
            {ClosedHat, "Xxox Xxox .... ...."},
            {Snare,     ".... X..g xgxg XxXx"},
            {Kick,      "X.x. ...x .... ...."},
        };
        s.bass = "R--8 ..R. R.5. 7-A.";
        s.comp = "..C. ..c. .C.. C.c.";
        s.pianoProgram = 7; // clavinet
        s.bassProgram = 33;
        s.padProgram = 50;
        s.bassVelocity = 104;
        s.variations = {{"B",
            {
                {ClosedHat, "Xxox Xxox Xxox Xx.x"},
                {OpenHat,   ".... .... .... ..x."},
                {Snare,     ".... X..g .g.. X..g"},
                {Kick,      "X..x ..x. ..X. .x.."},
            },
            {}, "R.8. .R.5 ..R. 7-A.", ".C.. ..C. c..C ..c.", ".X.x X.x. .X.x X.xX"}};
        s.guitar = "x.Xx .xX. x.Xx .xX.";
        s.guitarVoicing = GuitarVoicing::High;
        s.guitarProgram = 27;
        s.guitarVelocity = 78;
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Waltz";
        s.tempo = 132;
        s.beatsPerBar = 3;
        s.bars = 2;
        s.swing = 0.6;
        s.drums = {
            {Kick,      "X... .. | X... .."},
            {ClosedHat, "..x. x. | ..x. x."},
            {Ride,      "x.x. x. | x.x. xx"},
        };
        s.fill = {
            {Ride,  "x.x. .."},
            {Snare, "..x. xX"},
            {Kick,  "X... .."},
        };
        s.bass = "R--- -- | 5--- --";
        s.comp = "..C- C- | ..C- C-";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 48;
        s.variations = {{"B", {}, {}, "R--- 5- | 3--- 5-", "C-.. C- | ..C- C-", ""}};
        s.guitar = "1-3- 5- | 1-3- 6-";
        s.guitar = "d-D--- d-D---"; // lute strums, also leaning on beat two
        s.guitarProgram = 24;
        s.guitarVelocity = 60;
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Reggae";
        s.tempo = 76;
        s.swing = 0.3;
        s.crashNote = 0;
        s.drums = {
            {ClosedHat, "xoxo xoxo"},
            {SideStick, ".... x..."},
            {Kick,      ".... X..."},
        };
        s.fill = {
            {ClosedHat, "xoxo ...."},
            {Snare,     ".... xxXX"},
            {Kick,      ".... X..."},
        };
        s.bass = "R--R 5-..";
        s.comp = ".c.c .c.c";
        s.guitar = ".D.d .D.d";
        s.guitarVoicing = GuitarVoicing::High;
        s.guitarProgram = 27; // clean electric guitar
        s.guitarVelocity = 84;
        s.pianoProgram = 16;  // drawbar organ doubling the skank
        s.bassProgram = 33;
        s.padProgram = 48;
        s.compVelocity = 64;
        s.variations = {{"B", {}, {}, "R--. 5-3-", ".c.c .ccc", ".D.d .DdD"}};
        styles.push_back(s);
    }
    {
        Style s;
        s.name = "Shuffle Blues";
        s.tempo = 100;
        s.stepsPerBeat = 3;
        s.drums = {
            {ClosedHat, "x.x X.x x.x X.x"},
            {Snare,     "... X.. ... X.."},
            {Kick,      "X.. ... X.. ..."},
        };
        s.fill = {
            {ClosedHat, "x.x X.x ... ..."},
            {Snare,     "... X.. x.x XxX"},
            {Kick,      "X.. ... X.. ..."},
        };
        s.bass = "R-3 5-6 7-6 5-3";
        s.comp = "..c ..C ..c ..C";
        s.pianoProgram = 0;
        s.bassProgram = 33;
        s.padProgram = 16;
        s.variations = {{"B", {}, {}, "R-8 7-6 5-6 7-A", "c.C ..c ..C ..c", "D.. ..d D.. ..d"}};
        s.guitar = "X.x X.x X.x X.x";
        s.guitarVoicing = GuitarVoicing::Power;
        s.guitarProgram = 29; // overdriven guitar
        s.guitarVelocity = 82;
        styles.push_back(s);
    }
    {
        // Slow swing ballad with brushes: soft swishes on the snare, a pat
        // on two and four, the bass in half notes and sparse piano chords.
        // "In Four" walks the bass and moves the brushes onto the ride.
        Style s;
        s.name = "Jazz Ballad";
        s.tempo = 66;
        s.bars = 2;
        s.swing = 1.0;
        s.crashNote = 0;
        s.drums = {
            {Snare,    "g.og g.og | g.og g.og"},
            {PedalHat, "..x. ..x. | ..x. ..x."},
            {Kick,     "o... .... | o... ...."},
        };
        s.fill = {
            {Snare,    "g.og gogx"},
            {PedalHat, "..x. ...."},
            {Kick,     "o... ...o"},
        };
        s.bass = "R--- 5--- | R--- 5-A-";
        s.comp = "C--- ---- | ..c- ----";
        s.guitar = "d--- ---- | .... d---";
        s.pianoProgram = 0;
        s.bassProgram = 32;  // acoustic bass
        s.padProgram = 48;
        s.bassVelocity = 92;
        s.compVelocity = 64;
        s.guitarProgram = 26; // jazz guitar
        s.guitarVelocity = 52;
        s.variations = {{"In Four",
            {
                {Ride,     "o.xo o.xo | o.xo o.xo"},
                {Snare,    "g... g... | g... g..g"},
                {PedalHat, "..x. ..x. | ..x. ..x."},
                {Kick,     "g... .... | g... ...."},
            },
            {}, "R-3- 5-A- | R-5- 8-A-", "C-.. ..c- | ..C- ....", ""}};
        styles.push_back(s);
    }
    {
        // Swung 3/4: the ride plays "ding, ding-a-ding", the hi-hat closes
        // on two and three, the bass holds a dotted half. "Walking" walks
        // in three and lets the snare comp along.
        Style s;
        s.name = "Jazz Waltz";
        s.tempo = 150;
        s.beatsPerBar = 3;
        s.bars = 2;
        s.swing = 1.0;
        s.drums = {
            {Ride,     "x.Xx x. | x.Xx xx"},
            {PedalHat, "..x. x. | ..x. x."},
            {Kick,     "o..... | o....."},
        };
        s.fill = {
            {Ride,  "x.Xx .."},
            {Snare, "...g xX"},
            {Kick,  "o....."},
        };
        s.bass = "R----- | 5---A-";
        s.comp = "..C..c | C-...c";
        s.guitar = "..d.d. | ..d.d.";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 48;
        s.bassVelocity = 96;
        s.compVelocity = 68;
        s.guitarProgram = 26;
        s.guitarVelocity = 56;
        s.variations = {{"Walking",
            {
                {Ride,     "x.Xx x. | x.Xx xx"},
                {PedalHat, "..x. x. | ..x. x."},
                {Snare,    "....g. | ..g..g"},
                {Kick,     "o..... | o....."},
            },
            {}, "R-3-5- | 8-5-A-", "C-..c. | ..C-..", ""}};
        styles.push_back(s);
    }
    {
        // Fast bebop: a flatter swing, walking quarters with approach notes,
        // short piano stabs on the off-beats and an occasional kick "bomb".
        // "Bombs" lets the drummer comp harder on snare and kick.
        Style s;
        s.name = "Bebop";
        s.tempo = 240;
        s.bars = 2;
        s.swing = 0.7;
        s.drums = {
            {Ride,     "x.Xx x.Xx | x.Xx x.Xx"},
            {PedalHat, "..x. ..x. | ..x. ..x."},
            {Snare,    "...g .... | .g.. ..x."},
            {Kick,     ".... .... | ...X ...."},
        };
        s.fill = {
            {Ride,     "x.Xx ...."},
            {Snare,    "x.xx .x.X"},
            {Kick,     "...x ...X"},
        };
        s.bass = "R-3- 5-A- | 8-7- 5-A-";
        s.comp = ".c.. ...C | ..c. .C..";
        s.guitar = "...d .... | .d.. ....";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 49;
        s.bassVelocity = 100;
        s.compVelocity = 70;
        s.guitarProgram = 26;
        s.guitarVelocity = 56;
        s.variations = {{"Bombs",
            {
                {Ride,     "x.Xx x.Xx | x.Xx x.Xx"},
                {PedalHat, "..x. ..x. | ..x. ..x."},
                {Snare,    "..g. .x.g | .g.. x..X"},
                {Kick,     "...x .... | .x.. ...X"},
            },
            {}, "", "c..C ..c. | .C.. c..C", ""}};
        styles.push_back(s);
    }
    {
        // Big band swing: feathered kick on every beat, the guitar chops
        // quarter notes, the piano drops a few high "plinks". The pad is a
        // brass section to switch on for the shout chorus; "Shout" hits the
        // accents with the whole band.
        Style s;
        s.name = "Big Band Swing";
        s.tempo = 160;
        s.bars = 2;
        s.swing = 1.0;
        s.drums = {
            {Ride,     "x.Xx x.Xx | x.Xx x.Xx"},
            {PedalHat, "..x. ..x. | ..x. ..x."},
            {Kick,     "g.g. g.g. | g.g. g.g."},
            {Snare,    ".... .... | .... ...g"},
        };
        s.fill = {
            {Ride,  "x.Xx ...."},
            {Snare, "..x. x.xX"},
            {Kick,  "g.g. ...X"},
        };
        s.bass = "R-3- 5-6- | 8-6- 5-A-";
        s.comp = ".... ...c | .... .c..";
        s.guitar = "d.D. d.D. | d.D. d.D.";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 61;   // brass section
        s.bassVelocity = 100;
        s.compVelocity = 66;
        s.guitarProgram = 25; // acoustic rhythm guitar
        s.guitarVelocity = 68;
        s.variations = {{"Shout",
            {
                {Ride,     "X.Xx X.Xx | X.Xx X.Xx"},
                {PedalHat, "..x. ..x. | ..x. ..x."},
                {Kick,     "g.gX g.g. | gX.. g..X"},
                {Snare,    "...X ..x. | .X.. ...X"},
            },
            {}, "", "C... ..C. | .C.. ...C", ""}};
        styles.push_back(s);
    }
    {
        // Afro-Cuban 6/8 (bembé), counted in four dotted quarters: the bell
        // plays the standard 12/8 pattern over congas and shaker, the bass
        // and piano answer each other. "Ride Bell" moves the bell pattern
        // onto the ride cymbal, as a jazz drummer would.
        Style s;
        s.name = "Afro-Cuban 6/8";
        s.tempo = 104;
        s.stepsPerBeat = 3;
        s.crashNote = 0;
        s.drums = {
            {Cowbell,   "X.x .xx .x. x.x"},
            {Shaker,    "xox xox xox xox"},
            {HighConga, "..x ..x ..x ..."},
            {LowConga,  "... ... ... .xx"},
            {Kick,      "X.. ... X.. ..."},
        };
        s.fill = {
            {Cowbell,   "X.x .xx ... ..."},
            {HighConga, "... ... x.x x.."},
            {LowConga,  "... ... .x. .xX"},
            {Kick,      "X.. ... X.. ..X"},
        };
        s.bass = "R-. ..5 8-. .5A";
        s.comp = "C.c .C. c.C .c.";
        s.guitar = "d.. .d. d.. .d.";
        s.pianoProgram = 0;
        s.bassProgram = 32;
        s.padProgram = 48;
        s.bassVelocity = 98;
        s.compVelocity = 70;
        s.guitarProgram = 26;
        s.guitarVelocity = 58;
        s.variations = {{"Ride Bell",
            {
                {RideBell,  "X.x .xx .x. x.x"},
                {Shaker,    "xox xox xox xox"},
                {HighConga, "..x ..x ..x ..."},
                {LowConga,  "... ... ... .xx"},
                {Kick,      "X.. ... X.. ..."},
            },
            {}, "R-- 5-- 8-- 5-A", "1.3 5.3 1.3 5.3", ""}};
        styles.push_back(s);
    }
    {
        // Baroque minuet: no drums, harpsichord and cello as the continuo.
        // The harpsichord marks all three beats with the first one leaning;
        // "Moving" walks the bass in quarters, "Lute" lets a nylon guitar
        // pick the chords instead of the harpsichord.
        Style s;
        s.name = "Minuet";
        s.tempo = 112;
        s.beatsPerBar = 3;
        s.bars = 2;
        s.crashNote = 0;
        s.bass = "R----- R---5-";
        s.comp = "C-c-c- C-..c-";
        s.pianoProgram = 6;  // harpsichord
        s.bassProgram = 42;  // cello
        s.padProgram = 48;   // strings
        s.bassVelocity = 84;
        s.compVelocity = 70;
        s.guitar = "1-5-6- 1-5-6-"; // a quiet lute along with the harpsichord
        s.guitarProgram = 24;           // nylon guitar, standing in for a lute
        s.guitarVelocity = 60;
        s.variations = {
            {"Moving", {}, {}, "R-3-5- 8-5-3-", "C-..c- C-..c-", ""},
            {"Lute", {}, {}, "", "...... ......", "134565 134565"},
        };
        styles.push_back(s);
    }
    {
        // Sarabande: slow 3/4 with the weight on the second beat, which the
        // harpsichord holds. Strings sustain the harmony. "Double" is the
        // baroque ornamented repeat: the harpsichord runs in eighths.
        Style s;
        s.name = "Sarabande";
        s.tempo = 60;
        s.beatsPerBar = 3;
        s.bars = 2;
        s.crashNote = 0;
        s.bass = "R-8--- R-5---";
        s.comp = "c-C--- c-C--c";
        s.pianoProgram = 6;  // harpsichord
        s.bassProgram = 42;  // cello
        s.padProgram = 48;   // strings
        s.padDefault = true;
        s.bassVelocity = 80;
        s.compVelocity = 66;
        s.guitar = "d-D--- d-D---"; // lute strums, also leaning on beat two
        s.guitarProgram = 24;
        s.guitarVelocity = 60;
        s.variations = {
            {"Double", {}, {}, "R-5-8- R-5-3-", "123432 123432", ""},
        };
        styles.push_back(s);
    }

    {
        // Baroque gigue: a fast dance in 6/8 (two dotted-quarter beats) with
        // the long-short lilt of a quarter and an eighth. "Running" fills
        // the harpsichord with eighths, "Leaping" jumps the bass by octaves.
        Style s;
        s.name = "Gigue";
        s.tempo = 112;
        s.beatsPerBar = 2;
        s.stepsPerBeat = 3;
        s.bars = 2;
        s.crashNote = 0;
        s.bass = "R-5 R-5 8-5 3-A";
        s.comp = "C-c C-c C-c C-c";
        s.guitar = "1-4 6-4 1-4 6-4"; // lute
        s.pianoProgram = 6;  // harpsichord
        s.bassProgram = 42;  // cello
        s.padProgram = 48;   // strings
        s.bassVelocity = 86;
        s.compVelocity = 70;
        s.guitarProgram = 24;
        s.guitarVelocity = 58;
        s.variations = {
            {"Running", {}, {}, "", "123 432 123 432", ""},
            {"Leaping", {}, {}, "R-8 5-8 R-8 5-A", "", ""},
        };
        styles.push_back(s);
    }
    {
        // Canon over a ground bass, as in Pachelbel's: the cello plays a
        // half note per chord (two chords a bar), strings hold the chords.
        // The variations speed up the harpsichord, like the canon's voices:
        // "Eighths" and "Sixteenths" break the chords.
        Style s;
        s.name = "Canon";
        s.tempo = 56;
        s.stepsPerBeat = 4;
        s.crashNote = 0;
        s.bass = "R-------R-------";
        s.comp = "C---c---C---c---";
        s.guitar = "1-4-5-6-1-4-5-6-"; // lute
        s.pianoProgram = 6;  // harpsichord
        s.bassProgram = 42;  // cello
        s.padProgram = 48;   // strings
        s.padDefault = true;
        s.bassVelocity = 80;
        s.compVelocity = 62;
        s.guitarProgram = 24;
        s.guitarVelocity = 56;
        s.variations = {
            {"Eighths", {}, {}, "", "1-2-3-2-1-2-3-2-", ""},
            {"Sixteenths", {}, {}, "", "1234432112344321", ""},
        };
        styles.push_back(s);
    }

    for (auto &s : styles)
        s = normalizedStyle(s);
    return styles;
}

} // namespace

Style normalizedStyle(Style s)
{
    for (auto &r : s.drums)
        r.steps = strip(r.steps);
    for (auto &r : s.fill)
        r.steps = strip(r.steps);
    s.bass = strip(s.bass);
    s.comp = strip(s.comp);
    for (auto &v : s.variations) {
        for (auto &r : v.drums)
            r.steps = strip(r.steps);
        for (auto &r : v.fill)
            r.steps = strip(r.steps);
        v.bass = strip(v.bass);
        v.comp = strip(v.comp);
        v.guitar = strip(v.guitar);
    }
    s.guitar = strip(s.guitar);
    return s;
}

const std::vector<DrumRow> &Style::drumsOf(int variation) const
{
    if (variation > 0 && variation <= static_cast<int>(variations.size())
        && !variations[variation - 1].drums.empty())
        return variations[variation - 1].drums;
    return drums;
}

const std::vector<DrumRow> &Style::fillOf(int variation) const
{
    if (variation > 0 && variation <= static_cast<int>(variations.size())
        && !variations[variation - 1].fill.empty())
        return variations[variation - 1].fill;
    return fill;
}

const std::string &Style::bassOf(int variation) const
{
    if (variation > 0 && variation <= static_cast<int>(variations.size())
        && !variations[variation - 1].bass.empty())
        return variations[variation - 1].bass;
    return bass;
}

const std::string &Style::compOf(int variation) const
{
    if (variation > 0 && variation <= static_cast<int>(variations.size())
        && !variations[variation - 1].comp.empty())
        return variations[variation - 1].comp;
    return comp;
}

const std::string &Style::guitarOf(int variation) const
{
    if (variation > 0 && variation <= static_cast<int>(variations.size())
        && !variations[variation - 1].guitar.empty())
        return variations[variation - 1].guitar;
    return guitar;
}

int nextVariation(VariationMode mode, int current, int count, unsigned random)
{
    if (count < 2 || mode == VariationMode::Fixed)
        return current;
    if (mode == VariationMode::InTurn)
        return (current + 1) % count;
    return (current + 1 + static_cast<int>(random % static_cast<unsigned>(count - 1))) % count;
}

int variationInterval(int everyBars, int styleBars)
{
    const int bars = std::max(1, styleBars);
    return std::max(1, (std::max(1, everyBars) + bars - 1) / bars) * bars;
}

const std::vector<Style> &builtinStyles()
{
    static const std::vector<Style> styles = makeStyles();
    return styles;
}

bool validateStyle(const Style &s, std::string &error)
{
    auto fail = [&](const std::string &what) {
        error = s.name + ": " + what;
        return false;
    };
    if (s.stepsPerBeat <= 0 || 12 % s.stepsPerBeat != 0)
        return fail("stepsPerBeat must divide 12");
    auto length = [](const std::string &what, size_t got, int expected) {
        return what + " has " + std::to_string(got) + " steps, expected " + std::to_string(expected);
    };
    const int steps = s.stepCount();
    for (const auto &r : s.drums)
        if (static_cast<int>(r.steps.size()) != steps)
            return fail(length("drum row " + std::to_string(r.note), r.steps.size(), steps));
    for (const auto &r : s.fill)
        if (static_cast<int>(r.steps.size()) != s.stepsPerBar())
            return fail(length("fill row " + std::to_string(r.note), r.steps.size(), s.stepsPerBar()));
    if (static_cast<int>(s.bass.size()) != steps)
        return fail(length("bass pattern", s.bass.size(), steps));
    if (static_cast<int>(s.comp.size()) != steps)
        return fail(length("comp pattern", s.comp.size(), steps));
    if (!s.guitar.empty() && static_cast<int>(s.guitar.size()) != steps)
        return fail(length("guitar pattern", s.guitar.size(), steps));
    for (size_t i = 0; i < s.variations.size(); ++i) {
        const StyleVariation &v = s.variations[i];
        const std::string where = "variation '" + v.name + "': ";
        // Reserved for the variation setting and for progression markers
        // ("[Main]", "[auto]", matched without regard to case).
        std::string key = v.name;
        for (auto &c : key)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (key.empty() || key == "main" || key == "auto" || key == "in-turn" || key == "random"
            || v.name.find_first_of("[]|") != std::string::npos)
            return fail("a variation cannot be named '" + v.name + "'");
        for (size_t j = 0; j < i; ++j)
            if (s.variations[j].name == v.name)
                return fail("two variations are named '" + v.name + "'");
        for (const auto &r : v.drums)
            if (static_cast<int>(r.steps.size()) != steps)
                return fail(where + length("drum row " + std::to_string(r.note), r.steps.size(), steps));
        for (const auto &r : v.fill)
            if (static_cast<int>(r.steps.size()) != s.stepsPerBar())
                return fail(where + length("fill row " + std::to_string(r.note), r.steps.size(), s.stepsPerBar()));
        if (!v.bass.empty() && static_cast<int>(v.bass.size()) != steps)
            return fail(where + length("bass pattern", v.bass.size(), steps));
        if (!v.comp.empty() && static_cast<int>(v.comp.size()) != steps)
            return fail(where + length("comp pattern", v.comp.size(), steps));
        if (!v.guitar.empty() && static_cast<int>(v.guitar.size()) != steps)
            return fail(where + length("guitar pattern", v.guitar.size(), steps));
    }
    return true;
}

namespace {

// `track` patterns (bass, comp) turn a step inside a note that has no
// counterpart on the old grid into a hold instead of a rest.
std::string resizePattern(const std::string &old, const Style &from, int beats, int spb, int oldBars, int newBars,
                          bool track)
{
    std::string result;
    result.reserve(static_cast<size_t>(newBars * beats * spb));
    for (int bar = 0; bar < newBars; ++bar) {
        const int srcBar = bar % oldBars;
        for (int beat = 0; beat < beats; ++beat) {
            for (int sub = 0; sub < spb; ++sub) {
                char c = '.';
                if (beat < from.beatsPerBar) {
                    const int pos = sub * from.stepsPerBeat; // in units of 1/(spb*oldSpb) beat
                    const size_t index = static_cast<size_t>(srcBar * from.stepsPerBar() + beat * from.stepsPerBeat
                                                             + pos / spb);
                    if (index < old.size()) {
                        if (pos % spb == 0)
                            c = old[index];
                        else if (track && old[index] != '.')
                            c = '-';
                    }
                }
                result += c;
            }
        }
    }
    return result;
}

} // namespace

Style resizedStyle(const Style &style, int beatsPerBar, int stepsPerBeat, int bars)
{
    Style s = style;
    s.beatsPerBar = beatsPerBar;
    s.stepsPerBeat = stepsPerBeat;
    s.bars = bars;
    for (auto &r : s.drums)
        r.steps = resizePattern(r.steps, style, beatsPerBar, stepsPerBeat, style.bars, bars, false);
    for (auto &r : s.fill)
        r.steps = resizePattern(r.steps, style, beatsPerBar, stepsPerBeat, 1, 1, false);
    s.bass = resizePattern(style.bass, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
    s.comp = resizePattern(style.comp, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
    if (!style.guitar.empty())
        s.guitar = resizePattern(style.guitar, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
    for (auto &v : s.variations) {
        for (auto &r : v.drums)
            r.steps = resizePattern(r.steps, style, beatsPerBar, stepsPerBeat, style.bars, bars, false);
        for (auto &r : v.fill)
            r.steps = resizePattern(r.steps, style, beatsPerBar, stepsPerBeat, 1, 1, false);
        if (!v.bass.empty()) // an empty part stays "same as main"
            v.bass = resizePattern(v.bass, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
        if (!v.comp.empty())
            v.comp = resizePattern(v.comp, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
        if (!v.guitar.empty())
            v.guitar = resizePattern(v.guitar, style, beatsPerBar, stepsPerBeat, style.bars, bars, true);
    }
    return s;
}

} // namespace mc
