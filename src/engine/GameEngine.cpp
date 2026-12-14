#include "GameEngine.h"

// ---- Card implementations ----

QString Card::suitSymbol() const {
    switch (suit) {
        case Clubs:     return "\u2663";
        case Diamonds:  return "\u2666";
        case Hearts:    return "\u2665";
        case Spades:    return "\u2660";
        default:        return "";
    }
}
QString Card::rankString() const {
    switch (rank) {
        case Ace:     return "A"; case Two:     return "2";
        case Three:   return "3"; case Four:    return "4";
        case Five:    return "5"; case Six:     return "6";
        case Seven:   return "7"; case Eight:   return "8";
        case Nine:    return "9"; case Ten:     return "10";
        case Jack:    return "J"; case Queen:   return "Q";
        case King:    return "K";
        default:      return "";
    }
}
QString Card::toString() const {
    if (isEmpty()) return "Empty";
    QString s = rankString() + suitSymbol();
    if (!faceUp) s.prepend("?");
    return s;
}
QColor Card::color() const { return isRed() ? Qt::red : Qt::black; }

// ---- Pile implementations ----

void Pile::addCard(const Card& card) { cards.prepend(card); }
void Pile::addCards(const QVector<Card>& newCards) {
    for (auto it = newCards.rbegin(); it != newCards.rend(); ++it)
        cards.prepend(*it);
}
Card Pile::takeTop() { if (cards.isEmpty()) return Card(); return cards.takeFirst(); }
Card Pile::topCard() const { return cards.isEmpty() ? Card() : cards.first(); }
bool Pile::isEmpty() const { return cards.isEmpty(); }
int Pile::count() const { return cards.size(); }
void Pile::clear() { cards.clear(); }
Card Pile::bottomCard() const { return cards.isEmpty() ? Card() : cards.last(); }
const QVector<Card>& Pile::allCards() const { return cards; }
QVector<Card>& Pile::mutableAllCards() { return cards; }

// ---- StockPile implementations ----

StockPile::StockPile(const QVector<Card>& deckCards) {
    // cards[0] = top = last card dealt
    // All stock cards are face-down
    for (auto it = deckCards.rbegin(); it != deckCards.rend(); ++it) {
        Card c = *it;
        c.faceUp = false;
        cards.prepend(c);
    }
}

int StockPile::draw(int n, Pile& waste) {
    int drawn = 0;
    for (int i = 0; i < n; ++i) {
        if (cards.isEmpty()) break;
        // Sequential: stock.takeTop() => waste.addCard()
        Card c = cards.takeFirst();
        waste.addCard(c);
        drawn++;
    }
    return drawn;
}

void StockPile::recycleFrom(Pile& waste) {
    // Move all waste cards to stock, reversing the draw order.
    // Sequential draw: stock.takeTop() => waste.addCard()
    // Sequential recycle: waste.takeTop() => stock.addCard()
    // This preserves original identity order after full cycles.
    while (!waste.isEmpty()) {
        Card c = waste.takeTop();
        c.faceUp = false; // All stock cards are face-down
        addCard(c);
    }
}

// ---- Foundation implementations ----

bool Foundation::canPlace(const Card& card) const {
    if (card.isEmpty()) return false;
    if (cards.isEmpty()) return card.rank == Card::Ace;
    Card top = this->topCard();
    return top.suit == card.suit && card.rank == top.rank + 1;
}
void Foundation::placeCard(const Card& card) {
    if (canPlace(card)) addCard(card);
}

bool Foundation::isLegalFoundation() const {
    if (count() != 13) return false;
    const auto& all = cards; // top-first: all[0] = King, all[12] = Ace
    // Bottom card (index 12) should be Ace
    if (all[12].rank != Card::Ace || !all[12].faceUp) return false;
    Card::Suit suit = all[12].suit;
    for (int i = 13; i >= 1; --i) {
        if (all[13 - i].rank != static_cast<Card::Rank>(i) ||
            all[13 - i].suit != suit ||
            !all[13 - i].faceUp) return false;
    }
    return true;
}

// ---- TableauPile implementations ----

bool TableauPile::canPlace(const Card& card) const {
    if (card.isEmpty()) return false;
    if (cards.isEmpty()) return card.rank == Card::King;
    Card top = this->topCard();
    bool colorOk = (top.isRed() && card.isBlack()) || (top.isBlack() && card.isRed());
    return colorOk && card.rank == top.rank - 1;
}
void TableauPile::placeCard(const Card& card) {
    if (canPlace(card)) addCard(card);
}

// ---- GameState implementations ----

GameState::GameState() : GameState(3) {}
GameState::GameState(int drawCount)
    : drawCountMode(qBound(1, drawCount, 3)) {
    tableauPiles.resize(7);
    foundationsPiles.resize(4);
}

void GameState::newGame(int drawCount) {
    drawCountMode = qBound(1, drawCount, 3);
    undoStack.clear();
    // Reset scorer state (previously only cleared piles/history)
    m_score = 0;
    m_moves = 0;
    m_wastePacketVisible = 0;

    // Clear all existing piles
    stockPile.clear();
    wastePile.clear();
    for (auto& t : tableauPiles) t.clear();
    for (auto& f : foundationsPiles) f.clear();

    // Build and shuffle deck
    QVector<Card> deck;
    deck.reserve(52);
    const auto suits = {Card::Spades, Card::Hearts, Card::Diamonds, Card::Clubs};
    for (auto suit : suits)
        for (int r = 1; r <= 13; ++r)
            deck.append(Card(suit, static_cast<Card::Rank>(r)));

    auto rng = QRandomGenerator::securelySeeded();
    for (int i = 51; i > 0; --i) {
        int j = rng.bounded(i + 1);
        std::swap(deck[i], deck[j]);
    }

    // Deal tableau: col i has i+1 cards
    // cards[0] = top, cards[last] = bottom
    // Only top card (last added) is faceUp
    for (int col = 0; col < 7; ++col) {
        // Collect cards for this column
        QVector<Card> colCards;
        colCards.reserve(col + 1);
        for (int row = 0; row <= col; ++row)
            colCards.append(deck.takeFirst());
        // colCards[0] is bottom-most, colCards[col] is top-most
        // Add in order: first = bottom (faceDown), last = top (faceUp)
        for (int row = 0; row <= col; ++row) {
            Card c = colCards[row];
            c.faceUp = (row == col); // Only the top card is faceUp
            tableauPiles[col].addCard(c);
        }
    }

    // Remaining go to stock
    stockPile = StockPile(deck);
}

void GameState::drawFromStock() {
    // No-op draw: if stock is empty AND waste is empty, don't create history
    if (stockPile.isEmpty() && wastePile.isEmpty())
        return;

    takeSnapshot();

    bool didRecycle = false;
    if (stockPile.isEmpty()) {
        // Recycle waste to stock — only score when waste is actually non-empty
        if (!wastePile.isEmpty()) {
            stockPile.recycleFrom(wastePile);
            wastePile.clear();
            didRecycle = true;
        }
    }

    // Count current packet size: min(drawCountMode, stock before draw)
    int packetSize = std::min(drawCountMode, static_cast<int>(stockPile.count()));

    // Sequential draw: stock.takeTop() => waste.addCard() for each card
    // Cards entering waste become faceUp
    for (int i = 0; i < drawCountMode; ++i) {
        if (stockPile.cards.isEmpty()) break;
        Card c = stockPile.cards.takeFirst();
        c.faceUp = true;
        wastePile.addCard(c);
    }
    
    // Track visible packet count for fan rendering
    if (didRecycle) {
        // Fresh packet from recycle: show full packet
        m_wastePacketVisible = packetSize;
    } else {
        // Normal draw: show the new packet size
        m_wastePacketVisible = packetSize;
    }

    // Scoring contract: draw = 0 (free). Recycle = -20 only when waste was non-empty.
    if (didRecycle) {
        m_score -= 20;
        m_moves++;
    }
}

void GameState::takeSnapshot() {
    // Rolling 50: append then trim to MAX_UNDO
    Pile sCopy; sCopy.addCards(stockPile.allCards());
    Pile wCopy; wCopy.addCards(wastePile.allCards());
    QVector<TableauPile> tCopy;
    tCopy.reserve(7);
    for (int i = 0; i < 7; ++i) {
        TableauPile tp; tp.addCards(tableauPiles[i].allCards());
        tCopy.append(tp);
    }
    QVector<Foundation> fCopy;
    fCopy.reserve(4);
    for (int i = 0; i < 4; ++i) {
        Foundation fp; fp.addCards(foundationsPiles[i].allCards());
        fCopy.append(fp);
    }
    undoStack.append(Snapshot(sCopy, wCopy, tCopy, fCopy, m_score, m_moves, m_wastePacketVisible));

    // Trim to rolling 50 oldest discard
    while (static_cast<int>(undoStack.size()) > MAX_UNDO) {
        undoStack.removeFirst();
    }
}

// Helper: check if two cards are alternating color
static bool colorsAlternate(const Card& a, const Card& b) {
    return a.isRed() != b.isRed();
}

bool GameState::canMove(int srcPileIdx, int cardIdx, int dstPileIdx) const {
    // Reject src==dst
    if (srcPileIdx == dstPileIdx) return false;

    // Reject negative indices
    if (cardIdx < 0) return false;

    Card card; // The card to be moved (top of the prefix = index 0)
    bool isTableauSource = false;

    // ---- Source validation ----
    if (srcPileIdx == 0) return false; // Cannot move from stock

    if (srcPileIdx == 1) { // Waste - only top card (index 0)
        if (wastePile.isEmpty() || cardIdx != 0) return false;
        card = wastePile.topCard();
    } else if (srcPileIdx >= 2 && srcPileIdx <= 8) { // Tableau
        int col = srcPileIdx - 2;
        const auto& pile = tableauPiles[col];
        if (static_cast<int>(pile.count()) <= cardIdx) return false;
        const auto& all = pile.allCards();

        // Validate ALL cards in prefix [0..cardIdx] are faceUp
        for (int i = 0; i <= cardIdx; ++i) {
            if (!all[i].faceUp) return false;
        }

        // Validate prefix is top-first ascending: cards[0]=top, cards[1] deeper
        // For top-first vector, ranks INCREASE going deeper: all[i].rank == all[i-1].rank+1
        // e.g. [Q, K]: Q(12)→K(13) is ascending, legal.
        for (int i = 1; i <= cardIdx; ++i) {
            if (all[i].rank != all[i-1].rank + 1) return false;
            if (!colorsAlternate(all[i-1], all[i])) return false;
        }

        card = all[cardIdx]; // Validate against base/deepest card for destination
        isTableauSource = true;
    } else { // Foundation (indices 9-12)
        int fIdx = srcPileIdx - 9;
        if (fIdx < 0 || fIdx >= 4) return false;
        if (cardIdx != 0) return false; // Only top card from foundation
        card = foundationsPiles[fIdx].topCard();
    }

    if (card.isEmpty()) return false;

    // ---- Destination validation ----
    if (dstPileIdx == 0) return false; // Cannot move to stock
    if (dstPileIdx == 1) return false; // Cannot move to waste

    // Foundation→foundation is disallowed: equivalent-suit duplicate place,
    // no legitimate gameplay need, and enables point-farming exploits.
    if (srcPileIdx >= 9 && srcPileIdx <= 12 && dstPileIdx >= 9 && dstPileIdx <= 12)
        return false;

    if (dstPileIdx >= 2 && dstPileIdx <= 8) { // Tableau destination
        int col = dstPileIdx - 2;
        return tableauPiles[col].canPlace(card);
    } else if (dstPileIdx >= 9 && dstPileIdx <= 12) { // Foundation destination
        int fIdx = dstPileIdx - 9;
        if (fIdx < 0 || fIdx >= 4) return false;
        // Only single card can go to foundation
        if (srcPileIdx >= 2 && cardIdx > 0) return false;
        return foundationsPiles[fIdx].canPlace(card);
    }

    return false;
}

void GameState::executeMove(int srcPileIdx, int cardIdx, int dstPileIdx) {
    // Validate first (no-op on invalid input)
    if (!canMove(srcPileIdx, cardIdx, dstPileIdx)) return;

    // Create undo snapshot before mutation
    takeSnapshot();

    // Determine what cards to move (PREFIX [0..cardIdx])
    QVector<Card> movedCards;

    if (srcPileIdx == 1) { // Waste
        if (!wastePile.isEmpty())
            movedCards.append(wastePile.takeTop());
    } else if (srcPileIdx >= 2 && srcPileIdx <= 8) { // Tableau
        int col = srcPileIdx - 2;
        const auto& all = tableauPiles[col].allCards();
        // Move prefix [0..cardIdx] inclusive
        for (int i = 0; i <= cardIdx; ++i)
            movedCards.append(all[i]);
        // Remove prefix from source: keep [cardIdx+1..end]
        // The new top (if any) gets flipped faceUp
        QVector<Card> remaining;
        for (int i = cardIdx + 1; i < static_cast<int>(all.size()); ++i)
            remaining.append(all[i]);
        // Flip the newly exposed top card — only score when faceDown→faceUp
        if (!remaining.isEmpty()) {
            bool wasFaceDown = !remaining[0].faceUp;
            remaining[0].faceUp = true;
            if (wasFaceDown) {
                m_score += 5; // +5 for exposing a hidden card
            }
        }
        tableauPiles[col] = TableauPile();
        tableauPiles[col].addCards(remaining);
    } else if (srcPileIdx >= 9 && srcPileIdx <= 12) { // Foundation
        int fIdx = srcPileIdx - 9;
        if (!foundationsPiles[fIdx].isEmpty())
            movedCards.append(foundationsPiles[fIdx].takeTop());
    }

    // Place on destination, preserving internal order:
    // movedCards = [top, ..., deepest] (top-first from source)
    // To prepend correctly: add deepest first (bottom of moved set), then ..., then top (new top)
    // canMove already validated the top card fits the destination.
    // Intermediate cards bypass canPlace - just add directly.
    if (dstPileIdx >= 2 && dstPileIdx <= 8) {
        int col = dstPileIdx - 2;
        // Add in reverse: deepest first, top last (becomes new top)
        // Use addCard for all - canMove already validated placement
        for (int i = static_cast<int>(movedCards.size()) - 1; i >= 0; --i) {
            tableauPiles[col].addCard(movedCards[i]);
        }
    } else if (dstPileIdx >= 9 && dstPileIdx <= 12) {
        int fIdx = dstPileIdx - 9;
        foundationsPiles[fIdx].placeCard(movedCards.last());
    }
    // Destination scoring (applies to all valid destinations):
    if (dstPileIdx >= 9 && dstPileIdx <= 12) {
        m_score += 10; m_moves++; // +10 to-foundation
    } else if (dstPileIdx >= 2) {
        // Tableau destination scoring:
        // waste→tableau = +5, counts as a move
        // foundation→tableau = -15 (penalty), counts as a move
        // tableau→tableau = 0 points (neutral), but still counts as a move
        if (srcPileIdx == 1) {
            m_score += 5; m_moves++;  // waste->tableau
        } else if (srcPileIdx >= 9 && srcPileIdx <= 12) {
            m_score -= 15; m_moves++; // foundation→tableau
        } else {
            m_moves++; // tableau→tableau: 0 points but counts as move
        }
    }

    // Reduce visible packet count when waste top is played to ANY destination
    if (srcPileIdx == 1) {
        if (m_wastePacketVisible > 0) {
            m_wastePacketVisible--;
            // Classic fan policy: if packet exhausted and waste has cards, expose previous top
            if (m_wastePacketVisible == 0 && wastePile.count() > 0) {
                m_wastePacketVisible = 1;
            }
        }
    }
}

bool GameState::undo() {
    if (undoStack.isEmpty()) return false;
    Snapshot snap = undoStack.takeLast();
    stockPile.clear();
    stockPile.addCards(snap.stock.allCards());
    wastePile.clear();
    wastePile.addCards(snap.waste.allCards());
    tableauPiles = snap.tableau;
    foundationsPiles = snap.foundations;
    // Restore scorer state for undo-coherent scoring
    m_score = snap.score;
    m_moves = snap.moves;
    m_wastePacketVisible = snap.wastePacketVisible;
    return true;
}

bool GameState::isWon() const {
    // Check all foundations are legal (13 cards, Ace-King of same suit)
    for (const auto& f : foundationsPiles) {
        if (!f.isLegalFoundation()) return false;
    }
    // Check all other piles are empty
    if (!stockPile.isEmpty()) return false;
    if (!wastePile.isEmpty()) return false;
    for (const auto& t : tableauPiles) {
        if (!t.isEmpty()) return false;
    }
    return true;
}
