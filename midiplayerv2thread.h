#ifndef MIDIPLAYERV2THREAD_H
#define MIDIPLAYERV2THREAD_H

// Copyright 2023 by Linwood Ferguson, licensed under GNU GPLv3

#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QTimer>

#include <alsa/asoundlib.h>

#include <atomic>

class midiPlayerV2;
class MainWindow;

class midiplayerV2Thread : public QThread
{
    Q_OBJECT

public:
    midiplayerV2Thread(midiPlayerV2 *parent, MainWindow* mp);
    ~midiplayerV2Thread();
    void play(int startAtMeasure, int volumeScale, int tempoScale);
    void stop();
    void getQueueInfo();
    bool openSequencerInitialize();
    void setTempoScale(int tempoScale);
    void setVolumeScale(int volumeScale);

    unsigned int startAtTick = 0;     // What tick are we starting from (this is an offset so the queue starts at zero)

    // These come from the queue info call and are also visible to the update routine in the caller
    std::atomic<unsigned int> currentQueueTick{0};         // Queue clock tick
    std::atomic<unsigned int> currentQueueEventCount{0};   // Count of events in queue
    std::atomic<unsigned int> currentMeasure{0};           // Calculated from queue tick
    std::atomic<unsigned int> currentQueueTempo{0};        // as uSec per quarter note (before any tempo scaling via skew
    unsigned int outputFree;               // Queue free event space
    unsigned int outputSize;               // Queue Actual Size
    std::atomic<unsigned int> currentIsRunning{0};         // This is defined as "status bits" plural - haven't found definition

    // ALSA connection/queue working data structures
    snd_seq_t* handle;
    int queue;
    snd_seq_addr_t sourceAddress;
    snd_seq_addr_t destAddress;

protected:
    void run() Q_DECL_OVERRIDE;

signals:

private slots:
    void gooseThread();
    void queueInfoDebugOutput();

private:
    QMutex mutex;                  // Coordinate access to thread
    QWaitCondition condition;

    enum RequestType {none, abort, startPlay, playing, playWaiting, stopPlay};
    RequestType pendingRequest = none;  // GUI requests, protected by mutex

    QString errorEncountered;  // Does this need to be somehow linked to parent?
    midiPlayerV2 * ourParent;    // can't define as explicit pdfdocument due to header load sequences
    MainWindow* mParent;
    QTimer *workTimer;         // Periodic time interval when we don't have anything to do (but need to check frequently)
    QTimer *queueInfoDebug = nullptr;    // Only used if we are debugging queue info periodically
    std::atomic<int> lastTickProcessed{-1};
    void drainQueue();
    void sendAllOff();
    // Parameters from start play call
    int m_startAtMeasure;
    int m_volumeScale = 100;
    int m_tempoScale;
    bool debugMidiSendDetails;
    void applyTempoScale(bool force = false);
    bool tempoScaleChanged = false;
    std::atomic<unsigned int> lookAheadTicks{0};  // Zero disables time-based limiting
    bool withinLookAhead(unsigned int eventTick);
};

#endif // MIDIPLAYERV2THREAD_H
