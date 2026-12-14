# MidiCombo

A background band for musicians on Linux: drums, bass, piano/comp, guitar and pad,
played through the ALSA sequencer. Qt 6 user interface.

## Modes

**Chord Progression**: type a progression (or pick a song) and the band
loops it. **Help** in the tab, or **Help ▸ Song Help…** (F1), explains songs,
the progression text and variation markers.

```
| Dm7 | G7 | Cmaj7 | % |        # '%' repeats the previous bar
| Bbmaj7 Gm7 | Cm7 F7 |          # two chords share a bar evenly
| C / / G7 |                     # '/' repeats the previous chord (3+1 beats)
[B] | F | G |                   # play the style variation B from here on
```

Supported qualities: `C Cm Cdim Caug Csus2 Csus4 C5 C7 Cmaj7 Cm7 Cm7b5 Cdim7
CmMaj7 C6 Cm6 C7sus4 Cadd9 C9 Cmaj9 Cm9 C7#5 C7b9`, plus slash chords (`C/E`).

**Live MIDI Chords**: connect a keyboard. The notes you play in the chord
zone (by default below C4) are analysed, and the band follows the detected
chord. A single key plays a major chord, two keys a power chord (root and
fifth, no third). The lower key is the root, but a fourth counts as an
inverted fifth: G+C gives C5/G. Three or more keys are detected as full
chords. Keys pressed within 40 ms count as one chord, so the band doesn't
jump between chords while you strike a chord. The chord stays latched after
you release the keys. MIDI thru can
forward your playing to channel 4 so you can hear yourself.

## Song files

**File ▸ Save Song As…** (Ctrl+S) stores the current song (style, tempo,
swing, transpose, progression and band settings) as XML. **File ▸ Open
Songs…** (Ctrl+O) loads a file. Its songs are added to the song list and
the first one is applied. A file can hold several songs:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<midicombo-songs version="1">
    <song name="Slow Blues">
        <style>Shuffle Blues</style>
        <tempo>72</tempo>
        <swing>0</swing>
        <transpose>0</transpose>
        <progression>| F7 | Bb7 | F7 | F7 |
| Bb7 | Bb7 | F7 | F7 |
| C7 | Bb7 | F7 | C7 |</progression>
        <band>
            <part name="drums" enabled="true" program="0" volume="100"/>
            <part name="bass" enabled="true" program="33" volume="100"/>
            <part name="piano" enabled="true" program="0" volume="100"/>
            <part name="pad" enabled="false" program="16" volume="90"/>
        </band>
    </song>
</midicombo-songs>
```

Everything except `<progression>` is optional. A missing value keeps the
style default, so hand-written files can be short. While a song is
selected, switching the style only changes the patterns and keeps the
song's swing and band settings. Preset files of earlier versions
(`<midicombo-presets>`) are still read. `program` is the GM
program number counted from 0 (for drums, the drum kit number).

## MIDI export

**File ▸ Export MIDI File…** (Ctrl+Shift+E) writes the band as it plays the
chord progression to a Standard MIDI File (format 1, 480 ticks per quarter).
It uses the current style, tempo, swing, transpose, variations and band
settings, including instruments and volumes. Every enabled part gets its own
track on the channel it uses live, so the drums stay on channel 10. Ask for
the progression to be played once or several times. The file starts without
a count-in, and the last notes ring out for up to a bar. Humanized
velocities and random variations come from a seed based on the song name,
so exporting a song twice gives the same file. The meter is written as
beats per bar over 4, so 6/8 styles appear as 2/4 with triplets.

## Styles

Pop Rock, Ballad, Swing Jazz, Bossa Nova, Funk, Waltz (3/4), Reggae,
Shuffle Blues, the jazz styles Jazz Ballad (brushes), Jazz Waltz (3/4),
Bebop, Big Band Swing and Afro-Cuban 6/8, and the baroque Minuet (3/4), Sarabande (3/4), Gigue (6/8)
and Canon, which play harpsichord, cello and lute without drums. They are
defined as step patterns in `src/Style.cpp`.
More styles come from style files or the style editor.

### Guitar

The guitar is a band part of its own, next to piano/comp, with its own
instrument and pattern, and it strums: the strings of a chord follow each
other by a few milliseconds, low to high on a down strum and high to low on
an up strum. A guitar pattern uses `D`/`d` for loud/soft down strums,
`U`/`u` for up strums on the top strings, `X`/`x` for short palm-muted
chugs on the low strings, and `1`–`6` for single strings. Every style
chooses one of three voicings:

- **full**: six-string barre chords, for strumming
- **power**: root, fifth and octave, for distorted rock and metal guitars
- **high**: small chords on the top strings, for reggae and ska skanks and
  funk scratching

All built-in and example styles have a guitar part. Where the comp used to
be a guitar (Bossa Nova, Reggae, country, samba, folk, rock, metal and the
Jamaican styles), the guitar now plays that pattern, and the comp has keys:
piano, honky-tonk piano or organ. A style file without `<guitar>` leaves the
guitar silent.

### Variations

A style can have variations: alternative drum, bass, comp and guitar patterns, so
the band doesn't repeat the same bars for the whole song. All built-in
styles have a variation **B**, and every example style has a named one,
such as **Walking**, **Montuno**, **Breakdown**, **Half-Time** or **Chorus**.

**Variation** in the toolbar chooses what the band plays:

- **Auto: in turn** (the default) goes through the main pattern and the
  variations in order, every 8 bars. **every … bars** sets the distance,
  rounded up to whole patterns.
- **Auto: random** picks a different one each time.
- **Main** or a variation's name stays on that pattern.

The label next to it shows what is playing, and a change takes effect at
the next bar. Songs store this setting. Styles without variations
disable the control.

A progression can also choose the variation per section with markers:
`[Chorus]` plays the variation **Chorus** from that bar on, `[Main]` the
main pattern, and `[auto]` returns to the toolbar setting. The built-in
song **Pop Verse and Chorus in G** shows how:

```
[Main]
| G | D | Em | C |
| G | D | C  | % |
[B]
| C | G | D  | Em |
| C | G | D  | %  |
```

Bars with a marker ignore the toolbar setting; the others follow it. A
marker the style doesn't know shows a warning below the editor. The
progression view shows the marker where the variation changes.

### Style editor

**Window ▸ Style Editor…** (Ctrl+E) opens a separate window to change a
style or create a new one, and to hear the result while you edit. The
main window stays usable, so the band can keep playing.
**Help** (F1) in the editor, or **Help ▸ Style Editor Help…** in the main
window, opens this guide in a window of its own.

The window, from top to bottom:

- **Edit** chooses the style to load: any built-in or loaded style.
  **New** starts from a simple rock beat, and **Revert** discards the
  changes since the last load or apply. Unapplied changes are shown with
  `*` in the title, and you're asked before they are discarded.
- **Style**: name, tempo, beats per bar, steps per beat (quarters, eighths,
  triplets, sixteenths, sextuplets or 12), number of bars, swing, and the
  crash cymbal on phrase starts.
- **Instruments**: program and velocity for comp and bass, close or power
  chords for the comp, and the pad program and whether the pad is on by
  default.
- **Pattern** chooses what the grids show: the main pattern or a variation.
  **Add Variation** copies the pattern shown, so you only change what
  should differ. **Rename…** and **Remove** act on the open variation.
  Switch off **Own drums**, **Own bass**, **Own comp** or **Own guitar** to let that part
  play the main pattern; the Fill tab has the same switch.
- **Groove** tab: the drum grid with the bass, comp and guitar tracks below it,
  step by step in line. Bars are marked by heavy lines and bold numbers.
- **Fill** tab: a one-bar drum grid played on the last bar of each phrase.
  Switching it on starts it from the first bar of the groove.

Editing the patterns:

- **Drums** are a grid with one row per instrument. Click a step to set or
  clear it, shift-click for an accent, right-click to cycle the velocity
  (normal, accent, soft, ghost), drag to paint. With the keyboard, the
  arrow keys move, `x` `X` `o` `g` set a step, Space toggles and `.` or Del
  clears. Click an instrument name to change, move, clear or remove it;
  "+ add drum…" adds a row (kit pieces, a percussion submenu, or any GM
  note).
- **Bass** and **comp** are tracks: each note is a bar that lasts until
  the next note or rest. Click a step and type a token (bass
  `R 3 5 6 7 8 A`, comp `C c 1`–`9`, guitar `D d U u X x 1`–`6`), `-` to
  hold, `.` or Del for a rest;
  the cursor moves on as you type. Drag a note to change its length,
  double-click to add or remove a note, right-click for the list of tokens.
- Changing the meter keeps the steps that fit the new grid, notes keep
  their length, and extra bars repeat the existing ones. Going to a coarser
  grid drops the steps in between; **Revert** brings them back.

Trying and keeping a style:

- **Test** (Ctrl+T) plays the edited style with the band right away, with
  its tempo, swing and instruments, without changing the style list or the
  main window's settings. Edits are heard from the next bar. Pressing Test
  again, Stop in the main window, or closing the editor goes back to the
  selected style; if Test started the band, it stops it too. Test plays
  the pattern open in the editor and follows **Pattern**. The chords
  come from the current mode, so it works with the progression or a live
  keyboard.
- **Apply** (Ctrl+Return) puts the style into the style list and selects
  it, so the band plays it at once. Apply it under a new name to make a
  copy; using the name of another style replaces that style after asking.
- **Save to File…** applies the style and writes it to a style file,
  which is loaded again on the next start. Saving into an existing style
  file keeps the other styles in it, but the file is rewritten, so XML
  comments are lost.
- Applied but unsaved styles, including changed built-in styles, last
  until you quit.

A typical session: pick a style that is close to what you want under
**Edit**, give it a new name, press **Test**, change the grid and tracks
until it sounds right, then **Save to File…**.

How the editor maps to the XML, and what exactly it writes, is described
in [syntax.md](syntax.md#the-style-editor).

### Style files

More styles can be loaded from XML with **File ▸ Load Styles…** (Ctrl+L).
Loaded files are reloaded automatically on the next start. **File ▸ Forget
Loaded Styles** goes back to the built-in set. A loaded style with the same
name as an existing one replaces it, so built-in styles can be overridden.

`examples/styles/` contains Country Two-Step, Country Train Beat, Cha-Cha,
Samba, 12/8 Slow Blues, 6/8 Folk, Disco, Blues Rock, Hard Rock, Glam Metal,
Sleaze Rock, Heavy Metal, Heavy Metal (Double Bass), Symphonic Rock, Grunge,
the Jamaican styles Mento, Ska, Rocksteady and Rockers, and the jazz styles
Two-Feel Swing, Mambo, Samba Jazz, Jazz Funk and Soul Jazz (installed to
`share/midicombo/styles`).

`examples/classic/` holds classical styles for harpsichord, organ, strings,
piano and winds, one file per composer (installed to
`share/midicombo/classic`):

- `bach.xml`: Bach Prelude, Bach Chorale, Bach Bourrée, Bach Air
- `handel.xml`: Handel Hornpipe (3/2), Handel Largo, Handel Overture, Handel March
- `haydn.xml`: Haydn Sonata (Alberti bass), Haydn Minuet, Haydn Quartet, Haydn Andante (2/4)

In these styles the guitar part plays a trumpet, horn, violin or flute
line, and the floor tom stands in for the timpani. The baroque Minuet,
Sarabande, Gigue and Canon stay built in.

```xml
<midicombo-styles version="1">
    <style name="Country Two-Step">
        <meter beats="4" steps-per-beat="2" bars="2"/>
        <tempo>160</tempo>
        <swing amount="20" unit="8"/>        <!-- percent; unit 8 or 16 -->
        <crash drum="crash"/>                <!-- drum="none": no crash -->
        <drums>
            <row drum="closed-hat">XoXo XoXo | XoXo XoXo</row>
            <row drum="snare">     ..X. ..X. | ..X. ..X.</row>
            <row note="36">        X... X... | X... X...</row>
        </drums>
        <fill>                               <!-- optional, exactly one bar -->
            <row drum="snare">..x. xxXX</row>
        </fill>
        <bass program="33" velocity="100">R-.. 5-.. | R-.. 5-A-</bass>
        <comp program="25" velocity="80"> ..C. ..C. | ..C. ..C.</comp>
        <pad program="22" enabled="false"/>
    </style>
</midicombo-styles>
```

- Every pattern has `beats × steps-per-beat × bars` steps. `steps-per-beat`
  must divide 12: 2 = eighths, 3 = triplets (12/8, 6/8), 4 = sixteenths.
  Whitespace and `|` are ignored.
- Drums: `X` accent, `x` normal, `o` soft, `g` ghost, `.` rest. A row names
  its instrument with `note="38"` or `drum="snare"`. The names are kick,
  side-stick, snare, clap, closed-hat, pedal-hat, open-hat, low/mid/high-tom,
  floor-tom, crash, ride, ride-bell, splash, china, tambourine, cowbell,
  high/low-bongo, high/low/mute-conga, high/low-timbale, high/low-agogo,
  cabasa, shaker, short/long-guiro, claves, high/low-woodblock and triangle.
  The full list is in `src/StyleFile.cpp`.
- Bass: `R` root, `3` `5` `6` `7` `8` chord degrees, `A` chromatic approach
  to the next chord, `-` hold, `.` rest.
- Comp: `C`/`c` full chord loud/soft, `1`–`9` single chord tones (arpeggio),
  `-` hold, `.` rest. `<comp voicing="power">` plays power chords (root,
  fifth, octave in guitar range) instead of close-position chords.
- `program` is the GM program number counted from 0. A missing `<bass>` or
  `<comp>` makes that part rest.
- Errors are reported with the line number, e.g. *"bass pattern has 7 steps,
  expected 8"*.

## Importing MIDI files

`midicombo-import` makes a style and a song out of a Standard MIDI File, so
the band can play along with a tune you have as MIDI:

```
midicombo-import "ProudMary.mid"
```

It writes `proudmary-style.xml` and `proudmary-song.xml` and prints what
it found. In MidiCombo, load the style file first (**File ▸ Load Styles…**),
then the song file (**File ▸ Open Songs…**).

What it does:

- **Meter and tempo** come from the file; 6/8 and 12/8 count the dotted
  quarter as the beat. If the tempo changes, the one that lasts longest is
  used.
- **Grid**: eighths, triplets (shuffles) or sixteenths, from the note
  timing, plus swing when the off-beats come late.
- **Parts**: channel 10 is the drums. Bass, comp (piano, organ), guitar and
  pad are found by their General MIDI program and register. Other chord
  instruments only help to find the chords, and single-line melodies
  are ignored.
- **Chords**: one to four per bar, from how long the notes sound, for the
  song's progression.
- **Patterns**: the file is cut into blocks of 2 bars. The most common block
  becomes the main pattern, other blocks that recur become variations **B**
  and **C**, and a last bar that differs from the rest (a fill) becomes the
  fill. The song gets `[Main]`, `[B]` … markers where the sections change.

| Option | Meaning |
|---|---|
| `-o`, `--output-dir DIR` | where to write the files (default: current directory) |
| `-n`, `--name NAME` | name of the style and song (default: the title in the file, or the file name) |
| `-b`, `--bars N` | pattern length, 1–8 bars (default 2) |
| `-s`, `--steps N` | steps per beat instead of the detected grid |
| `--variations N` | most variations besides the main pattern (default 2, 0 = none) |
| `--drums`, `--bass`, `--comp`, `--guitar`, `--pad CH` | the MIDI channel (1–16) of that part, 0 = none |
| `-f`, `--force` | overwrite existing files |
| `-q`, `--quiet` | print only errors |

The result is a starting point: open the style in the style editor to tidy
the patterns, and check the chords in the song. Files with many
instruments, or whose instruments use the wrong programs, work better with
the channels given explicitly.

## Build

```
sudo apt install cmake g++ qt6-base-dev libasound2-dev pkg-config
cmake -S . -B build
cmake --build build -j
ctest --test-dir build      # chord parser/detector tests
./build/midicombo
```

`cmake --install build` (default prefix `/usr/local`) installs the program,
the example styles, a desktop entry and the application icon, so MidiCombo
appears in the application menu. The icon source is `icons/midicombo.svg`;
the PNG sizes are rendered from it with
`inkscape midicombo.svg -w N -h N -o midicombo-N.png`.

### Debian package

```
sudo apt install dpkg-dev       # in addition to the packages above
./make-deb.sh
sudo apt install ./bin/midicombo_0.1_amd64.deb
```

`make-deb.sh` builds in `build-deb/` with the prefix `/usr`, runs the tests
and writes the package to `bin/`. The dependencies are taken from the
libraries the program links; FluidSynth and the GM sound font are
recommended. The version comes from `project()` in `CMakeLists.txt`.

## Sound

MidiCombo produces MIDI, not audio. Start a General MIDI synth, e.g.:

```
fluidsynth -a pipewire -m alsa_seq -is /usr/share/sounds/sf2/FluidR3_GM.sf2
```

then choose it as **Output** in the app (press **Refresh** if it is not listed).
The app selects FluidSynth/TiMidity automatically on the first start.

MIDI channels: 1 piano/comp, 2 bass, 3 pad, 4 MIDI thru, 5 guitar, 10 drums.

## Source layout

| File | Purpose |
|---|---|
| `Chord`, `ChordDetector` | chord model, parsing, detection from held notes |
| `Progression` | progression text format, variation markers and built-in songs |
| `Style` | band style patterns |
| `BandEngine` | real-time sequencer thread (12 ticks per beat, swing, voice leading), offline rendering for MIDI export |
| `MidiSink` | output interface of the band: ALSA or a recorder for MIDI export |
| `MidiEngine` | ALSA sequencer client, ports and connections |
| `MainWindow`, `Widgets` | Qt user interface |
| `StyleEditor` | style editor window: drum grid, step tracks, test and apply |
| `StyleFile`, `SongFile` | reading and writing the XML style and song files |
| `MidiFile`, `MidiImport`, `ImportTool` | Standard MIDI File reader and writer, analysis into a style and song, `midicombo-import` |
| `icons/` | application icon (SVG source, rendered PNGs) and desktop entry |
