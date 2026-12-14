#include "Scorer.h"

Scorer::Scorer() = default;

// ---- Final scoring contract ----
// Draw from stock = 0 (free).
// Recycle waste to stock = -20 (only when waste non-empty).
// Waste → tableau = +5.
// Tableau → tableau = 0 (neutral).
// Card → foundation = +10.
// Foundation → tableau = -15 (penalty for reversing progress).
// Flip faceDown → faceUp = +5 (only when card was actually hidden).
// Foundation → foundation = DISALLOWED by canMove (no farming).
// Undo = exact snapshot restore (no additional penalty).
void Scorer::recordAction(Action action) {
    m_moves++;
    switch (action) {
        case Action::ToFoundation:    m_score += 10;  m_cardsToFdn++; break;
        case Action::WasteToTableau:  m_score += 5;   m_cardsToTab++; break;
        case Action::FromFoundation:  m_score -= 15;  break;
        case Action::FlipCard:        m_score += 5;   break;
        case Action::Recycle:         m_score -= 20;  break;
        case Action::Undo:            /* no penalty; exact snapshot restored */ break;
        case Action::None:            break;
    }
}

void Scorer::reset() {
    m_score = 0; m_moves = 0;
    m_cardsToFdn = 0; m_cardsToTab = 0;
}

QString Scorer::scoreString() const {
    return QString("%1").arg(m_score);
}

void StatsManager::gameStarted() {
    Stats s = loadStats();
    s.gamesPlayed++;
    persist(s);
}

void StatsManager::gameWon(int elapsedSeconds, int score) {
    Stats s = loadStats();
    s.gamesWon++;
    if (s.bestTime == 0 || elapsedSeconds < s.bestTime)
        s.bestTime = elapsedSeconds;
    if (score > s.bestScore)
        s.bestScore = score;
    persist(s);
}

StatsManager::Stats StatsManager::loadStats() const {
    Stats s;
    s.gamesPlayed = settings.value("stats/gamesPlayed", 0).toInt();
    s.gamesWon = settings.value("stats/gamesWon", 0).toInt();
    s.bestTime = settings.value("stats/bestTime", 0).toInt();
    s.bestScore = settings.value("stats/bestScore", 0).toInt();
    return s;
}

void StatsManager::resetStats() {
    settings.setValue("stats/gamesPlayed", 0);
    settings.setValue("stats/gamesWon", 0);
    settings.setValue("stats/bestTime", 0);
    settings.setValue("stats/bestScore", 0);
}

void StatsManager::persist(const Stats& s) {
    settings.setValue("stats/gamesPlayed", s.gamesPlayed);
    settings.setValue("stats/gamesWon", s.gamesWon);
    settings.setValue("stats/bestTime", s.bestTime);
    settings.setValue("stats/bestScore", s.bestScore);
}

// ---- Timer ----

Timer::Timer() = default;

void Timer::start() {
    frozen = false;
    frozenElapsed = 0;
    elapsed.start();
    running = true;
}

// Idempotent: second stop after first does not change elapsed time
void Timer::stop() {
    if (frozen) return; // already stopped, do nothing
    running = false;
    frozen = true;
    frozenElapsed = elapsed.elapsed();
}

void Timer::reset() {
    elapsed.invalidate();
    running = false;
    frozen = false;
    frozenElapsed = 0;
}

int Timer::elapsedSeconds() const {
    if (!elapsed.isValid()) return 0;
    if (frozen)
        return static_cast<int>(frozenElapsed / 1000);
    return static_cast<int>(elapsed.elapsed() / 1000);
}

QString Timer::formattedTime() const {
    int secs = elapsedSeconds();
    int mins = secs / 60;
    int rem = secs % 60;
    return QString("%1:%2").arg(mins, 2, 10, QChar('0'))
                               .arg(rem, 2, 10, QChar('0'));
}
