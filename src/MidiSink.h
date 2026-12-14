#pragma once

#include "MidiFile.h"

#include <vector>

namespace mc {

// Where the band sends its MIDI messages: the ALSA sequencer for live
// playback, or a MidiRecorder when the band is rendered to a file.
class MidiSink {
public:
    virtual ~MidiSink() = default;
    virtual void noteOn(int channel, int note, int velocity) = 0;
    virtual void noteOff(int channel, int note) = 0;
    virtual void controlChange(int channel, int controller, int value) = 0;
    virtual void programChange(int channel, int program) = 0;
    virtual void allNotesOff() = 0;
};

// Collects channel messages at the current tick, set by whoever drives it.
class MidiRecorder : public MidiSink {
public:
    long tick = 0;
    std::vector<MidiEvent> events; // in the order they were sent

    void noteOn(int channel, int note, int velocity) override { add(0x90 | channel, note, velocity); }
    void noteOff(int channel, int note) override { add(0x80 | channel, note, 0); }
    void controlChange(int channel, int controller, int value) override { add(0xb0 | channel, controller, value); }
    void programChange(int channel, int program) override { add(0xc0 | channel, program, -1); }
    void allNotesOff() override {}

private:
    void add(int status, int data1, int data2) { events.push_back({tick, status, data1, data2}); }
};

} // namespace mc
