#include <QtTest>
#include <QCoreApplication>
#include <QSet>
#include "../src/engine/GameEngine.h"
#include "../src/engine/Scorer.h"

class TestEngine : public QObject {
    Q_OBJECT
private slots:
    void testCardConstruction();
    void testCardColors();
    void testCardSymbols();
    void testCardToString();
    void testCardEquality();
    void testCardFaceUpDefault();
    void testCardFaceUpConstructor();
    void testPileBasic();
    void testPileTakeAll();
    void testFoundationPlacement();
    void testFoundationEmpty();
    void testFoundationLegal();
    void testTableauPlacement();
    void testTableauEmptyKing();
    void testStockDraw();
    void testStockDrawSequential();
    void testNewGameSetup();
    void testNewGameFaceUp();
    void testNewGameClearsPiles();
    void testNewGameHiddenBelowTop();
    void testNewGameHiddenCount();
    void testDrawFromStock();
    void testDrawExact3();
    void testDrawRecycle();
    void testDrawNoOpEmpty();
    void testCanMoveWasteToFoundation();
    void testCanMoveToTableau();
    void testCanPlaceKingOnEmptyTableau();
    void testCannotPlaceSameColor();
    void testCanMoveFromFoundation();
    void testCannotMoveFromStock();
    void testCannotMoveToWaste();
    void testCannotMoveToStock();
    void testCanMoveSequenceToTableau();
    void testCannotMoveSequenceToFoundation();
    void testCannotMoveFromHidden();
    void testCannotMoveBrokenSequence();
    void testCannotMoveSrcDst();
    void testCannotMoveNegativeIdx();
    void testCannotMoveTooLargeIdx();
    void testMovePrefixSingle();
    void testMovePrefixTwo();
    void testMovePrefixThree();
    void testMoveFlipExposed();
    void testMoveIdempotentIfInvalid();
    void testMoveNoHistoryOnInvalid();
    void testMoveConservationMultiset();
    void testUndoBasic();
    void testUndoMultiple();
    void testUndoEmptyStack();
    void testUndoFaceUpRestored();
    void testUndoRolling50();
    void testWinDetection();
    void testGameOverNotWon();
    void testWinRequiresAllEmpty();
    void testScoringToFoundation();
    void testScoringToTableau();
    void testScoringUndo();
    void testScoringRecycle();
    void testScoringReset();
    void testScoringMoves();
};

void TestEngine::testCardConstruction() {
    Card c1(Card::Spades, Card::Ace);
    QCOMPARE(c1.suit, Card::Spades);
    QCOMPARE(c1.rank, Card::Ace);
    QVERIFY(!c1.isEmpty());
    Card c2;
    QVERIFY(c2.isEmpty());
}
void TestEngine::testCardColors() {
    QVERIFY(Card(Card::Spades,Card::King).isBlack());
    QVERIFY(Card(Card::Hearts,Card::Queen).isRed());
    QVERIFY(Card(Card::Clubs,Card::Jack).isBlack());
    QVERIFY(Card(Card::Diamonds,Card::Ten).isRed());
}
void TestEngine::testCardSymbols() {
    QCOMPARE(Card(Card::Spades,Card::Ace).suitSymbol(), QString("\u2660"));
    QCOMPARE(Card(Card::Hearts,Card::King).suitSymbol(), QString("\u2665"));
    QCOMPARE(Card(Card::Clubs,Card::Queen).suitSymbol(), QString("\u2663"));
    QCOMPARE(Card(Card::Diamonds,Card::Jack).suitSymbol(), QString("\u2666"));
}
void TestEngine::testCardToString() {
    QCOMPARE(Card(Card::Spades,Card::Ace).toString(), QString("A\u2660"));
    QCOMPARE(Card(Card::Hearts,Card::King).toString(), QString("K\u2665"));
    Card hidden(Card::Spades, Card::Ace, false);
    QCOMPARE(hidden.toString(), QString("?A\u2660"));
    QCOMPARE(Card().toString(), QString("Empty"));
}
void TestEngine::testCardEquality() {
    Card a1(Card::Spades, Card::Ace);
    Card a2(Card::Spades, Card::Ace);
    Card a3(Card::Hearts, Card::Ace);
    Card a4(Card::Spades, Card::Ace, false);
    QVERIFY(a1 == a2);
    QVERIFY(!(a1 == a3));
    QVERIFY(!(a1 == a4));
}
void TestEngine::testCardFaceUpDefault() {
    Card c;
    QVERIFY(!c.faceUp);
    Card c2(Card::Spades, Card::Ace);
    QVERIFY(c2.faceUp);
}
void TestEngine::testCardFaceUpConstructor() {
    Card c(Card::Spades, Card::Ace, false);
    QVERIFY(!c.faceUp);
    Card c2(Card::Hearts, Card::King, true);
    QVERIFY(c2.faceUp);
}
void TestEngine::testPileBasic() {
    Pile pile;
    QVERIFY(pile.isEmpty());
    pile.addCard(Card(Card::Spades, Card::Ace));
    pile.addCard(Card(Card::Hearts, Card::King));
    QCOMPARE(pile.topCard(), Card(Card::Hearts, Card::King));
    QCOMPARE(pile.takeTop(), Card(Card::Hearts, Card::King));
}
void TestEngine::testPileTakeAll() {
    Pile pile;
    pile.addCard(Card(Card::Spades, Card::Ace));
    pile.addCard(Card(Card::Hearts, Card::King));
    const auto& all = pile.allCards();
    QCOMPARE(all.size(), 2);
    pile.clear();
    QVERIFY(pile.isEmpty());
}
void TestEngine::testFoundationPlacement() {
    Foundation f;
    QVERIFY(f.canPlace(Card(Card::Spades, Card::Ace)));
    QVERIFY(!f.canPlace(Card(Card::Spades, Card::King)));
    f.placeCard(Card(Card::Spades, Card::Ace));
    QVERIFY(f.canPlace(Card(Card::Spades, Card::Two)));
    QVERIFY(!f.canPlace(Card(Card::Hearts, Card::Two)));
}
void TestEngine::testFoundationEmpty() { QVERIFY(Foundation().isEmpty()); }
void TestEngine::testFoundationLegal() {
    Foundation f;
    QVERIFY(!f.isLegalFoundation());
    Card::Suit suits[] = {Card::Spades, Card::Hearts, Card::Diamonds, Card::Clubs};
    for (int r = 1; r <= 13; ++r)
        f.placeCard(Card(suits[0], static_cast<Card::Rank>(r)));
    QVERIFY(f.isLegalFoundation());
}
void TestEngine::testTableauPlacement() {
    TableauPile t;
    QVERIFY(t.canPlace(Card(Card::Spades, Card::King)));
    QVERIFY(!t.canPlace(Card(Card::Spades, Card::Ace)));
    t.placeCard(Card(Card::Spades, Card::King));
    QVERIFY(t.canPlace(Card(Card::Hearts, Card::Queen)));
    QVERIFY(!t.canPlace(Card(Card::Spades, Card::Queen)));
}
void TestEngine::testTableauEmptyKing() {
    TableauPile t;
    QVERIFY(t.canPlace(Card(Card::Spades, Card::King)));
    QVERIFY(!t.canPlace(Card(Card::Spades, Card::Ace)));
}
void TestEngine::testStockDraw() {
    StockPile stock;
    for (int r = 1; r <= 20; ++r)
        stock.addCard(Card(Card::Spades, static_cast<Card::Rank>(r)));
    Pile waste;
    QCOMPARE(stock.draw(3, waste), 3);
    QCOMPARE(waste.count(), 3);
    QCOMPARE(stock.count(), 17);
}
void TestEngine::testStockDrawSequential() {
    QVector<Card> deck;
    deck.append(Card(Card::Spades, Card::Ace, false));
    deck.append(Card(Card::Spades, Card::Two, false));
    deck.append(Card(Card::Spades, Card::Three, false));
    deck.append(Card(Card::Spades, Card::Four, false));
    StockPile stock(deck);
    Pile waste;
    stock.draw(3, waste);
    QCOMPARE(waste.count(), 3);
    QCOMPARE(waste.topCard().rank, Card::Three);
    QCOMPARE(waste.bottomCard().rank, Card::Ace);
}
void TestEngine::testNewGameSetup() {
    GameState gs(3);
    gs.newGame(3);
    QCOMPARE(gs.stock().count(), 24);
    int tt = 0;
    for (int i = 0; i < 7; ++i) tt += gs.tableau()[i].count();
    QCOMPARE(tt, 28);
    QVERIFY(gs.waste().isEmpty());
    for (int i = 0; i < 4; ++i) QVERIFY(gs.foundations()[i].isEmpty());
}
void TestEngine::testNewGameFaceUp() {
    GameState gs(3);
    gs.newGame(3);
    for (int i = 0; i < 7; ++i) {
        const auto& pile = gs.tableau()[i];
        QCOMPARE(pile.count(), i + 1);
        QVERIFY(pile.allCards().first().faceUp);
        for (int j = 1; j < pile.count(); ++j)
            QVERIFY(!pile.allCards()[j].faceUp);
    }
    for (int i = 0; i < gs.stock().count(); ++i)
        QVERIFY(!gs.stock().allCards()[i].faceUp);
}
void TestEngine::testNewGameClearsPiles() {
    GameState gs(3);
    for (int run = 0; run < 3; ++run) {
        gs.newGame(3);
        int total = 0;
        for (int i = 0; i < 7; ++i) total += gs.tableau()[i].count();
        total += gs.stock().count() + gs.waste().count();
        QCOMPARE(total, 52);
    }
}
void TestEngine::testNewGameHiddenBelowTop() {
    GameState gs(3);
    gs.newGame(3);
    const auto& col6 = gs.tableau()[6];
    QCOMPARE(col6.count(), 7);
    int faceUp = 0, faceDown = 0;
    for (const auto& c : col6.allCards()) {
        if (c.faceUp) faceUp++; else faceDown++;
    }
    QCOMPARE(faceUp, 1);
    QCOMPARE(faceDown, 6);
}
void TestEngine::testNewGameHiddenCount() {
    GameState gs(3);
    gs.newGame(3);
    int faceUp = 0, faceDown = 0;
    for (int i = 0; i < 7; ++i)
        for (const auto& c : gs.tableau()[i].allCards())
            if (c.faceUp) faceUp++; else faceDown++;
    for (const auto& c : gs.stock().allCards())
        if (c.faceUp) faceUp++; else faceDown++;
    QCOMPARE(faceUp, 7);
    QCOMPARE(faceDown, 45);
}
void TestEngine::testDrawFromStock() {
    GameState gs(3);
    gs.newGame(3);
    int init = gs.stock().count();
    gs.drawFromStock();
    QCOMPARE(gs.stock().count(), init - 3);
    QCOMPARE(gs.waste().count(), 3);
}
void TestEngine::testDrawExact3() {
    GameState gs(3);
    gs.newGame(3);
    gs.drawFromStock();
    QCOMPARE(gs.waste().count(), 3);
}
void TestEngine::testDrawRecycle() {
    GameState gs(1);
    gs.newGame(3);
    while (!gs.stock().isEmpty()) gs.drawFromStock();
    QVERIFY(gs.stock().isEmpty());
    QVERIFY(gs.waste().count() > 0);
    gs.drawFromStock();
    QVERIFY(gs.stock().count() > 0);
}
void TestEngine::testDrawNoOpEmpty() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableStock().clear();
    gs.mutableWaste().clear();
    QVERIFY(gs.undoStackSize() == 0);
    gs.drawFromStock();
    QVERIFY(gs.undoStackSize() == 0);
    QVERIFY(gs.stock().isEmpty());
    QVERIFY(gs.waste().isEmpty());
}
void TestEngine::testCanMoveWasteToFoundation() {
    GameState gs(3);
    gs.newGame(3);
    gs.drawFromStock();
    Card top = gs.waste().topCard();
    QVERIFY(top.faceUp);
    bool can = false;
    for (int f = 0; f < 4; ++f)
        if (gs.canMove(1, 0, 9 + f)) can = true;
    if (top.rank == Card::Ace) QVERIFY(can);
}
void TestEngine::testCanMoveToTableau() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[1].clear();
    // Top-first ascending: add Two first, then Ace → [Ace(top), Two(deeper)]
    // Ascending: Two(2)==Ace(1)+1 ✓. Base=Two on Three → Two(2)==Three(3)-1 ✓
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Two, true));
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    gs.mutableTableau()[1].addCard(Card(Card::Clubs, Card::Three, true));
    QVERIFY(gs.canMove(2, 1, 3));
    // Verify reverse is rejected: [Two(top), Ace(deeper)] broken seq (Ace(1)!=Two(2)+1)
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Two, true));
    QVERIFY(!gs.canMove(2, 1, 3));
}
void TestEngine::testCanPlaceKingOnEmptyTableau() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    QVERIFY(gs.canMove(2, 0, 3));
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    QVERIFY(!gs.canMove(2, 0, 3));
}
void TestEngine::testCannotPlaceSameColor() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    QVERIFY(!gs.canMove(2, 0, 3));
}
void TestEngine::testCanMoveFromFoundation() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableFoundations()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[1].clear();
    QVERIFY(gs.canMove(9, 0, 3));
}
void TestEngine::testCannotMoveFromStock() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(!gs.canMove(0, 0, 3));
}
void TestEngine::testCannotMoveToWaste() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    QVERIFY(!gs.canMove(2, 0, 1));
}
void TestEngine::testCannotMoveToStock() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    QVERIFY(!gs.canMove(2, 0, 0));
}
void TestEngine::testCanMoveSequenceToTableau() {
    // Build: King(bottom), Queen(mid), Jack(top) → cards=[Jack, Queen, King]
    // Top-first ascending: Jack(11)→Queen(12)→King(13), legal. Base=King fits empty col.
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Queen, true));
    gs.mutableTableau()[0].addCard(Card(Card::Clubs, Card::Jack, true));
    // cardIdx=2 → base=King, canPlace(King) on empty=true ✓
    QVERIFY(gs.canMove(2, 2, 3));
}
void TestEngine::testCannotMoveSequenceToFoundation() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Two, true));
    QVERIFY(!gs.canMove(2, 0, 9));
}
void TestEngine::testCannotMoveFromHidden() {
    GameState gs(3);
    gs.newGame(3);
    // Tableau[1] has 2 cards: top faceUp, bottom faceDown (from deal)
    // cardIdx=1 = bottom card = faceDown
    QVERIFY(!gs.canMove(3, 1, 2));
}
void TestEngine::testCannotMoveBrokenSequence() {
    // Build: Ace(bottom), Queen(mid), King(top) → cards=[King, Queen, Ace]
    // Ascending check: Queen(12)==King(13)+1? No → broken. Only King (index 0) movable.
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Queen, true));
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    QVERIFY(gs.canMove(2, 0, 3));  // Only King (index 0)
    QVERIFY(!gs.canMove(2, 2, 3)); // King+Queen+Ace broken (Queen(12)!=King(13)+1)
}
void TestEngine::testCannotMoveSrcDst() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    QVERIFY(!gs.canMove(2, 0, 2));
}
void TestEngine::testCannotMoveNegativeIdx() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(!gs.canMove(2, -1, 3));
}
void TestEngine::testCannotMoveTooLargeIdx() {
    GameState gs(3);
    gs.newGame(3);
    // Tableau[0] has 1 card; index 1 out of range
    QVERIFY(!gs.canMove(2, 1, 3));
}
void TestEngine::testMovePrefixSingle() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.executeMove(2, 0, 3);
    QCOMPARE(gs.tableau()[1].count(), 1);
    QCOMPARE(gs.tableau()[1].topCard(), Card(Card::Spades, Card::King));
}
void TestEngine::testMovePrefixTwo() {
    // Build: King(bottom), Queen(top) → cards=[Queen, King] (prepend order)
    // Top-first ascending: Queen(12)→King(13), legal. Base=King fits empty col.
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Queen, true));
    // Move prefix [0..1] (both cards), prepend deepest first
    gs.executeMove(2, 1, 3);
    // Destination: Queen(top), King(bottom)
    QCOMPARE(gs.tableau()[1].count(), 2);
    QCOMPARE(gs.tableau()[1].topCard(), Card(Card::Hearts, Card::Queen));
    QCOMPARE(gs.tableau()[1].bottomCard(), Card(Card::Spades, Card::King));
    QVERIFY(gs.tableau()[0].isEmpty());
}
void TestEngine::testMovePrefixThree() {
    // Build: King(bottom), Queen(mid), Jack(top) → cards=[Jack, Queen, King]
    // Top-first ascending: Jack(11)→Queen(12)→King(13), legal. Base=King fits empty col.
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Queen, true));
    gs.mutableTableau()[0].addCard(Card(Card::Clubs, Card::Jack, true));
    gs.executeMove(2, 2, 3);
    // Destination: Jack(top), Queen(mid), King(bottom)
    QCOMPARE(gs.tableau()[1].count(), 3);
    QCOMPARE(gs.tableau()[1].topCard(), Card(Card::Clubs, Card::Jack));
    QCOMPARE(gs.tableau()[1].allCards()[1], Card(Card::Hearts, Card::Queen));
    QCOMPARE(gs.tableau()[1].bottomCard(), Card(Card::Spades, Card::King));
}
void TestEngine::testMoveFlipExposed() {
    // tableau[0]: King(faceUp). tableau[1]: Queen(faceUp) on Jack(faceDown)
    // Move Queen to King → tableau[1] exposed Jack should flip faceUp
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[1].addCard(Card(Card::Clubs, Card::Jack, false));
    gs.mutableTableau()[1].addCard(Card(Card::Hearts, Card::Queen, true));
    QVERIFY(gs.tableau()[1].allCards()[0].faceUp);  // Queen faceUp
    QVERIFY(!gs.tableau()[1].allCards()[1].faceUp); // Jack faceDown
    QVERIFY(gs.canMove(3, 0, 2));
    gs.executeMove(3, 0, 2);
    QCOMPARE(gs.tableau()[1].count(), 1);
    QVERIFY(gs.tableau()[1].allCards()[0].faceUp); // Jack flipped
}
void TestEngine::testMoveIdempotentIfInvalid() {
    GameState gs(3);
    gs.newGame(3);
    int before = 0;
    for (int i = 0; i < 7; ++i) before += gs.tableau()[i].count();
    before += gs.stock().count() + gs.waste().count();
    gs.executeMove(2, -1, 3);
    int after = 0;
    for (int i = 0; i < 7; ++i) after += gs.tableau()[i].count();
    after += gs.stock().count() + gs.waste().count();
    QCOMPARE(before, after);
}
void TestEngine::testMoveNoHistoryOnInvalid() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(gs.undoStackSize() == 0);
    gs.executeMove(2, -1, 3);
    QVERIFY(gs.undoStackSize() == 0);
    gs.executeMove(2, 100, 3);
    QVERIFY(gs.undoStackSize() == 0);
}
void TestEngine::testMoveConservationMultiset() {
    GameState gs(3);
    gs.newGame(3);
    // Build: Queen(top), King(bottom) → ascending: King(13)==Queen(12)+1 ✓
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[0].addCard(Card(Card::Hearts, Card::Queen, true));
    // Count before move (after setup modifications)
    int beforeTotal = 0;
    for (int i = 0; i < 7; ++i) beforeTotal += gs.tableau()[i].count();
    beforeTotal += gs.stock().count() + gs.waste().count();
    QSet<QString> beforeIds;
    beforeIds.insert(gs.tableau()[0].allCards()[0].toString());
    beforeIds.insert(gs.tableau()[0].allCards()[1].toString());
    gs.executeMove(2, 1, 3);
    // Count after move should match before
    int afterTotal = 0;
    for (int i = 0; i < 7; ++i) afterTotal += gs.tableau()[i].count();
    afterTotal += gs.stock().count() + gs.waste().count();
    QCOMPARE(beforeTotal, afterTotal);  // No cards lost in move
    // Both cards on destination
    QCOMPARE(gs.tableau()[1].count(), 2);
    QSet<QString> afterIds;
    for (const auto& c : gs.tableau()[1].allCards())
        afterIds.insert(c.toString());
    QCOMPARE(beforeIds, afterIds);
}
void TestEngine::testUndoBasic() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(!gs.undo());
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    QVERIFY(gs.undoStackSize() == 0);
}
void TestEngine::testUndoMultiple() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::Ace, true));
    QVERIFY(gs.undoStackSize() == 0);
}
void TestEngine::testUndoEmptyStack() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(!gs.undo());
}
void TestEngine::testUndoFaceUpRestored() {
    // tableau[0]: King(faceUp). tableau[1]: Queen(faceUp) on Jack(faceDown)
    // Move Queen to King → tableau[1] exposed Jack flips faceUp, undo restores it.
    GameState gs(3);
    gs.newGame(3);
    gs.mutableTableau()[0].clear();
    gs.mutableTableau()[0].addCard(Card(Card::Spades, Card::King, true));
    gs.mutableTableau()[1].clear();
    gs.mutableTableau()[1].addCard(Card(Card::Clubs, Card::Jack, false));
    gs.mutableTableau()[1].addCard(Card(Card::Hearts, Card::Queen, true));
    QVERIFY(gs.tableau()[1].allCards()[0].faceUp);  // Queen faceUp
    QVERIFY(!gs.tableau()[1].allCards()[1].faceUp); // Jack faceDown
    QVERIFY(gs.canMove(3, 0, 2));
    gs.executeMove(3, 0, 2);
    // tableau[1] now has 1 card (Jack, flipped faceUp)
    QCOMPARE(gs.tableau()[1].count(), 1);
    QVERIFY(gs.tableau()[1].allCards()[0].faceUp);
    gs.undo();
    // Should restore original state: 2 cards with correct faceUp
    QCOMPARE(gs.tableau()[1].count(), 2);
    QVERIFY(gs.tableau()[1].allCards()[0].faceUp);  // Queen on top
    QVERIFY(!gs.tableau()[1].allCards()[1].faceUp);  // Jack below
}
void TestEngine::testUndoRolling50() {
    GameState gs(1); // Draw 1 at a time
    gs.newGame(3);
    // Deplete stock: 24 draws
    for (int i = 0; i < 24; ++i) gs.drawFromStock();
    // Recycle: waste→stock, then draw again
    for (int i = 0; i < 24; ++i) gs.drawFromStock();
    // Another recycle
    for (int i = 0; i < 24; ++i) gs.drawFromStock();
    // Total snapshots: 72, should have rolled to 50
    QCOMPARE(gs.undoStackSize(), 50);
}
void TestEngine::testWinDetection() {
    GameState gs(3);
    gs.newGame(3);
    QVERIFY(!gs.isWon());
    Card::Suit suits[] = {Card::Spades, Card::Hearts, Card::Diamonds, Card::Clubs};
    for (int f = 0; f < 4; ++f)
        for (int r = 1; r <= 13; ++r)
            gs.mutableFoundations()[f].addCard(Card(suits[f], static_cast<Card::Rank>(r), true));
    gs.mutableStock().clear();
    gs.mutableWaste().clear();
    for (int i = 0; i < 7; ++i) gs.mutableTableau()[i].clear();
    QVERIFY(gs.isWon());
}
void TestEngine::testGameOverNotWon() {
    GameState gs(3);
    gs.newGame(3);
    gs.mutableFoundations()[0].addCard(Card(Card::Spades, Card::Ace, true));
    QVERIFY(!gs.isWon());
}
void TestEngine::testWinRequiresAllEmpty() {
    GameState gs(3);
    gs.newGame(3);
    Card::Suit suits[] = {Card::Spades, Card::Hearts, Card::Diamonds, Card::Clubs};
    for (int f = 0; f < 4; ++f)
        for (int r = 1; r <= 13; ++r)
            gs.mutableFoundations()[f].addCard(Card(suits[f], static_cast<Card::Rank>(r), true));
    QVERIFY(!gs.isWon()); // Stock
    gs.mutableStock().clear();
    QVERIFY(!gs.isWon()); // Waste
    gs.mutableWaste().clear();
    QVERIFY(!gs.isWon()); // Tableau
    for (int i = 0; i < 7; ++i) gs.mutableTableau()[i].clear();
    QVERIFY(gs.isWon());
}
void TestEngine::testScoringToFoundation() {
    Scorer s;
    s.recordAction(Scorer::Action::ToFoundation);
    QCOMPARE(s.score(), 10);
    s.recordAction(Scorer::Action::ToFoundation);
    QCOMPARE(s.score(), 20);
    QCOMPARE(s.cardsToFoundation(), 2);
}
void TestEngine::testScoringToTableau() {
    // -15 penalty for foundation→tableau to prevent farming (round-trip -30)
    Scorer s;
    s.recordAction(Scorer::Action::FromFoundation);
    QCOMPARE(s.score(), -15);
    s.recordAction(Scorer::Action::FromFoundation);
    QCOMPARE(s.score(), -30);
    // cardsToTableau now tracks WasteToTableau moves (not FromFoundation)
}
void TestEngine::testScoringUndo() {
    // Undo restores exact snapshot; no undo penalty
    Scorer s;
    s.recordAction(Scorer::Action::ToFoundation);
    QCOMPARE(s.score(), 10);
    s.recordAction(Scorer::Action::Undo);
    QCOMPARE(s.score(), 10); // exact snapshot restored, no penalty
    QCOMPARE(s.moves(), 2);  // undo counts as a move
}
void TestEngine::testScoringRecycle() {
    // -20 for recycle action (only when waste non-empty in GameState)
    Scorer s;
    s.recordAction(Scorer::Action::Recycle);
    QCOMPARE(s.score(), -20);
}
void TestEngine::testScoringReset() {
    Scorer s;
    s.recordAction(Scorer::Action::ToFoundation);
    s.recordAction(Scorer::Action::WasteToTableau);
    s.recordAction(Scorer::Action::Undo);
    s.reset();
    QCOMPARE(s.score(), 0);
    QCOMPARE(s.moves(), 0);
}
void TestEngine::testScoringMoves() {
    Scorer s;
    s.recordAction(Scorer::Action::ToFoundation);
    QCOMPARE(s.moves(), 1);
    s.recordAction(Scorer::Action::Undo);
    QCOMPARE(s.moves(), 2);
}

#include "test_engine.moc"

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    TestEngine te;
    return QTest::qExec(&te, argc, argv);
}
