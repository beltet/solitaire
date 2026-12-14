#pragma once

#include <QString>
#include <QColor>
#include <QVector>
#include <QSet>
#include <QRandomGenerator>
#include <QDateTime>
#include <algorithm>
#include <stdexcept>

// ============================================================
// Card - Represents a single playing card
// Suit: Clubs(0), Diamonds(1), Hearts(2), Spades(3)
// Rank: None(0), Ace(1)..King(13)
// faceUp: true = visible/movable, false = hidden
// Empty card has Suit=Empty, Rank=0, faceUp=false
// ============================================================
struct Card {
    enum Suit { Clubs = 0, Diamonds, Hearts, Spades, Empty = -1 };
    enum Rank { None = 0, Ace = 1, Two = 2, Three = 3, Four = 4,
                Five = 5, Six = 6, Seven = 7, Eight = 8, Nine = 9,
                Ten = 10, Jack = 11, Queen = 12, King = 13 };

    Suit suit = Empty;
    Rank rank = None;
    bool faceUp = false;

    Card() = default;
    Card(Suit s, Rank r) : suit(s), rank(r), faceUp(true) {}
    Card(Suit s, Rank r, bool fu) : suit(s), rank(r), faceUp(fu) {}

    bool isEmpty() const { return suit == Empty; }
    bool isRed() const { return suit == Diamonds || suit == Hearts; }
    bool isBlack() const { return suit == Clubs || suit == Spades; }

    QString suitSymbol() const;
    QString rankString() const;
    QString toString() const;
    QColor color() const;

    bool operator==(const Card& other) const {
        return suit == other.suit && rank == other.rank && faceUp == other.faceUp;
    }
    bool operator!=(const Card& other) const { return !(*this == other); }
};

inline uint qHash(const Card& c) {
    return qHash(c.suit) ^ (qHash(c.rank) * 31) ^ (c.faceUp ? 0x12345678 : 0);
}

// ============================================================
// Pile - A stack of cards. cards[0] = top of pile.
// faceUp state is stored per-card in the vector.
// ============================================================
class Pile {
    friend class StockPile;
    friend class Foundation;
    friend class TableauPile;
    friend class GameState;

public:
    Pile() = default;

    void addCard(const Card& card);
    void addCards(const QVector<Card>& cards);
    Card takeTop();
    Card topCard() const;
    bool isEmpty() const;
    int count() const;
    void clear();
    Card bottomCard() const;
    const QVector<Card>& allCards() const;
    QVector<Card>& mutableAllCards();

private:
    QVector<Card> cards; // cards[0] = top (most recently added)
};

// ============================================================
// StockPile - Stock with recycle support
// ============================================================
class StockPile : public Pile {
public:
    StockPile() = default;
    explicit StockPile(const QVector<Card>& deckCards);

    // Draw n cards (1 or 3) from stock to waste, one at a time.
    // Each card: stock.takeTop() => waste.addCard().
    int draw(int n, Pile& waste);
    bool isDepleted() const { return isEmpty(); }

    // Recycle: move all waste cards to stock (face-down order).
    // waste.top() becomes stock.bottom().
    void recycleFrom(Pile& waste);
};

// ============================================================
// Foundation - Build-up pile by suit, Ace to King
// ============================================================
class Foundation : public Pile {
public:
    bool canPlace(const Card& card) const;
    void placeCard(const Card& card);
    bool isLegalFoundation() const;
};

// ============================================================
// TableauPile - Downward build by alternating color
// ============================================================
class TableauPile : public Pile {
public:
    bool canPlace(const Card& card) const;
    void placeCard(const Card& card);
};

// ============================================================
// GameState - Complete game state with move validation and undo
// ============================================================
class GameState {
public:
    GameState();
    explicit GameState(int drawCount);

    // Initialize a new game (clears everything)
    void newGame(int drawCount);

    // Draw from stock to waste (creates undo snapshot)
    void drawFromStock();

    // Getters
    const StockPile& stock() const { return stockPile; }
    const Pile& waste() const { return wastePile; }
    const QVector<TableauPile>& tableau() const { return tableauPiles; }
    const QVector<Foundation>& foundations() const { return foundationsPiles; }
    int drawCount() const { return drawCountMode; }
    int wastePacketVisible() const { return m_wastePacketVisible; }

    // Non-const accessors (for tests that need to manually manipulate)
    Pile& mutableWaste() { return wastePile; }
    StockPile& mutableStock() { return stockPile; }
    QVector<TableauPile>& mutableTableau() { return tableauPiles; }
    QVector<Foundation>& mutableFoundations() { return foundationsPiles; }

    // Move validation (index 0 = top card)
    // cardIdx=0 means top card; cardIdx>0 means a card deeper in the pile
    // Validates that cards[0..cardIdx] form a legal descending alternating sequence
    bool canMove(int srcPileIdx, int cardIdx, int dstPileIdx) const;

    // Execute a move (validates via canMove, creates snapshot, mutates)
    void executeMove(int srcPileIdx, int cardIdx, int dstPileIdx);

    // Undo the last move
    bool undo();

    // Check if the game is won (all 52 cards on foundations, all other piles empty)
    bool isWon() const;

    // Undo stack size
    int undoStackSize() const { return static_cast<int>(undoStack.size()); }

    // Snapshot for undo (includes scorer state for undo-coherent scoring)
    struct Snapshot {
        Pile stock;
        Pile waste;
        QVector<TableauPile> tableau;
        QVector<Foundation> foundations;
        int score = 0;
        int moves = 0;
        int wastePacketVisible = 0; // visible cards in current draw packet
        Snapshot() = default;
        Snapshot(const Pile& s, const Pile& w,
                  const QVector<TableauPile>& t,
                  const QVector<Foundation>& f,
                  int sc, int mv, int pw)
            : stock(s), waste(w), tableau(t), foundations(f), score(sc), moves(mv), wastePacketVisible(pw) {}
    };
    
    // Get scorer state (for snapshotting)
    int getScore() const { return m_score; }
    int getMoves() const { return m_moves; }
    // Restore scorer state (for undo)
    void restoreScore(int sc, int mv) { m_score = sc; m_moves = mv; }

private:
    void takeSnapshot();

    int drawCountMode;
    int m_score = 0;
    int m_moves = 0;
    int m_wastePacketVisible = 0; // visible cards in current draw packet for fan rendering
    StockPile stockPile;
    Pile wastePile;
    QVector<TableauPile> tableauPiles;
    QVector<Foundation> foundationsPiles;
    QVector<Snapshot> undoStack;
    static constexpr int MAX_UNDO = 50;
};
// Snapshot includes scorer state for undo coherence
struct Snapshot {
    Pile stock;
    Pile waste;
    QVector<TableauPile> tableau;
    QVector<Foundation> foundations;
    int score = 0;
    int moves = 0;
    Snapshot() = default;
    Snapshot(const Pile& s, const Pile& w,
             const QVector<TableauPile>& t,
             const QVector<Foundation>& f,
             int sc, int mv)
        : stock(s), waste(w), tableau(t), foundations(f),
          score(sc), moves(mv) {}
};
