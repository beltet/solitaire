#pragma once

#include <QObject>
#include <QSettings>
#include <QElapsedTimer>
#include <QString>

// ============================================================
// Scorer
// ============================================================
class Scorer {
public:
    Scorer();

    enum class Action {
        ToFoundation,   // +10
        WasteToTableau, // +5
        FromFoundation, // -15
        FlipCard,       // +5 (only when faceDown→faceUp)
        Recycle,        // -20 (only when waste non-empty)
        Undo,           // exact snapshot restore
        None
    };

    void recordAction(Action action);
    int score() const { return m_score; }
    int moves() const { return m_moves; }
    int cardsToFoundation() const { return m_cardsToFdn; }
    int cardsToTableau() const { return m_cardsToTab; }
    void reset();
    QString scoreString() const;

private:
    int m_score = 0;
    int m_moves = 0;
    int m_cardsToFdn = 0;
    int m_cardsToTab = 0;
};

// ============================================================
// StatsManager
// ============================================================
class StatsManager : public QObject {
    Q_OBJECT
public:
    explicit StatsManager(QObject* parent = nullptr)
        : QObject(parent),
          settings(QSettings::IniFormat, QSettings::UserScope,
                   "Solitaire", "solitaire") {}

    void gameStarted();
    void gameWon(int elapsedSeconds, int score);

    struct Stats {
        int gamesPlayed = 0;
        int gamesWon = 0;
        int bestTime = 0;
        int bestScore = 0;
    };

    Stats loadStats() const;
    void resetStats();

private:
    void persist(const Stats& s);
    QSettings settings;
};

// ============================================================
// Timer
// ============================================================
class Timer {
public:
    Timer();
    void start();
    void stop();
    void reset();
    int elapsedSeconds() const;
    QString formattedTime() const;

private:
    QElapsedTimer elapsed;
    bool running = false;
    bool frozen = false;     // Whether timer was stopped mid-way
    qint64 frozenElapsed = 0; // Elapsed time at freeze point
};
