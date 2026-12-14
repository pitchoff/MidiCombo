#pragma once

#include "BandEngine.h"
#include "ChordDetector.h"
#include "SongFile.h"

#include <QList>
#include <QStringList>
#include <QMainWindow>

#include <set>

class QAction;
class QCheckBox;
class QComboBox;
class QLabel;
class QPlainTextEdit;
class QSlider;
class QSpinBox;
class QTabWidget;
class QTimer;
class BeatIndicator;
class MidiEngine;
class NoteSpinBox;
class ProgressionView;
class StyleEditor;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(MidiEngine *midi, QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    struct PartControls {
        QCheckBox *enabled = nullptr;
        QComboBox *program = nullptr;
        QSlider *volume = nullptr;
    };

    void buildUi();
    QWidget *buildProgressionTab();
    QWidget *buildLiveTab();
    QWidget *buildBandBox();
    QWidget *buildConnectionBox();

    void togglePlay();
    void startBand(bool countIn);
    void stopBand();
    void updatePlayActions();

    void onStyleChanged(int index);
    void applyStyleDefaults(const mc::Style &style);
    void onSongChosen(int index);
    void applySong(const SongData &song);
    SongData currentSong(const QString &name) const;
    int addSong(const SongData &song);
    void openSongFile();
    void saveSongFile();
    void exportMidiFile();
    void openStyleFile();
    int loadStyleFile(const QString &path, bool interactive, QString *firstName = nullptr);
    void addStyle(const mc::Style &style);
    void forgetLoadedStyles();
    void showStyleEditor();
    void updateStyleEditor();
    void selectStyle(const QString &name);
    void testStyle(const mc::Style &style, int variation);
    void endStyleTest();
    void sendStyle(); // the current style, or the tested one, with its tempo and swing
    void sendVariation();
    void updateVariationCombo();
    QString variationKey() const; // "in-turn", "random", "Main" or a variation name
    void setVariationKey(const QString &key);
    const mc::Style &currentStyle() const;
    bool applyProgression();
    void checkProgressionVariations(); // warns about variations the style doesn't have
    ChordMode currentMode() const;

    void refreshPorts();
    void onOutputChosen(int index);
    void onInputChosen(int index);

    void onNoteOn(int channel, int note, int velocity);
    void onNoteOff(int channel, int note);
    void onControl(int channel, int controller, int value);
    bool inChordZone(int note) const;
    void detectChord();
    void updateHeldLabel();

    void onPosition(int bar, int beat, int beatsPerBar);
    void onBandChord(const QString &name);

    int partProgram(BandEngine::Part part) const; // the tested style's instrument while testing
    void sendPart(BandEngine::Part part);
    void sendMixer();

    void loadSettings();
    void saveSettings();

    MidiEngine *m_midi;
    BandEngine *m_engine;
    mc::ChordDetector m_detector;
    mc::Progression m_progression;
    std::vector<mc::Style> m_styles; // built-in styles first, then styles loaded from files
    QStringList m_styleFiles;
    QList<SongData> m_songs; // built-in songs first, then songs loaded from files
    StyleEditor *m_styleEditor = nullptr;
    mc::Style m_testStyle;         // style played while testing from the style editor
    int m_testVariation = 0;
    bool m_testing = false;
    bool m_testStartedBand = false; // stop the band when the test ends

    // Transport
    QAction *m_playAction = nullptr;
    QAction *m_stopAction = nullptr;
    QComboBox *m_styleCombo = nullptr;
    QComboBox *m_variationCombo = nullptr;
    QSpinBox *m_variationEvery = nullptr;
    QLabel *m_variationLabel = nullptr;
    QSpinBox *m_tempo = nullptr;
    QSlider *m_swing = nullptr;
    QLabel *m_swingLabel = nullptr;
    QCheckBox *m_countIn = nullptr;

    // Display
    QLabel *m_chordLabel = nullptr;
    QLabel *m_positionLabel = nullptr;
    BeatIndicator *m_beatIndicator = nullptr;
    QTabWidget *m_tabs = nullptr;

    // Progression mode
    QComboBox *m_songCombo = nullptr;
    QSpinBox *m_transpose = nullptr;
    QPlainTextEdit *m_progressionEdit = nullptr;
    QLabel *m_progressionError = nullptr;
    ProgressionView *m_progressionView = nullptr;
    QTimer *m_applyTimer = nullptr;

    // Live mode
    QCheckBox *m_useSplit = nullptr;
    NoteSpinBox *m_split = nullptr;
    QCheckBox *m_bassInversion = nullptr;
    QCheckBox *m_autoStart = nullptr;
    QComboBox *m_thruMode = nullptr;
    QComboBox *m_thruProgram = nullptr;
    QLabel *m_heldLabel = nullptr;
    QLabel *m_detectedLabel = nullptr;
    std::set<int> m_held;
    std::set<int> m_recent;   // chord-zone notes pressed since the detect timer started
    QTimer *m_detectTimer = nullptr; // collects keys pressed together into one chord
    std::set<int> m_thruNotes;

    // Band and connections
    PartControls m_parts[BandEngine::PartCount];
    QComboBox *m_outputCombo = nullptr;
    QComboBox *m_inputCombo = nullptr;
    QString m_outputId;
    QString m_inputId;
};
