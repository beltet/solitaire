// GameWindow.cpp - Reconstructed feature-complete GUI (r4 baseline)
// LABEL: reconstruction, not exact restore from preserved source
// Built from recovered r4 header + existing engine/CardPainter + verification contracts
// All features from r4 verification preserved and fixed

#include "GameWindow.h"
#include <QMessageBox>
#include <QActionGroup>
#include <QBoxLayout>
#include <QWindow>
#include <QScreen>
#include <QDesktopServices>
#include <QUrl>
#include <QKeySequence>
#include <QShortcut>
#include <QFontDatabase>
#include <QCoreApplication>
#include <QDebug>
#include <QSettings>
#include <QScopedValueRollback>
#include <QTimer>
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QResizeEvent>
#include <QShowEvent>
#include <QCloseEvent>
#include <QKeyEvent>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QTranslator>
#include <QApplication>

// ============================================================
// Card back design names (QT_TR_NOOP for stable lupdate extraction)
// ============================================================
static const char* BACK_NAMES_EN[] = {
    QT_TRANSLATE_NOOP("GameWindow", "Midnight Orrery"),
    QT_TRANSLATE_NOOP("GameWindow", "Tide Loom"),
    QT_TRANSLATE_NOOP("GameWindow", "Firefly Switchboard"),
    QT_TRANSLATE_NOOP("GameWindow", "Glasshouse After Rain")
};

// ============================================================
// GameCanvas implementation
// ============================================================

int GameCanvas::visibleWasteCount() const {
    if (!gameGS) return 0;
    return qBound(0, gameGS->wastePacketVisible(), qMin(3, int(gameGS->waste().count())));
}

QRect GameCanvas::topWasteRect() const {
    QRect r = wasteRect;
    r.translate(qMax(0, visibleWasteCount() - 1) * 16, 0);
    return r;
}
GameCanvas::GameCanvas(GameWindow* owner) : QWidget(owner), m_owner(owner) {
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent, false);
    setAcceptDrops(true);
}

void GameCanvas::setGameState(GameState* gs) {
    gameGS = gs;
    m_imageDirty = true;
    computeLayout();
    update();
}

void GameCanvas::setLogicalBoardSize(int w, int h) {
    logicalBoardW = w;
    logicalBoardH = h;
    m_imageDirty = true;
    computeLayout();
    update();
}

void GameCanvas::setScale(double scale) {
    if (qFuzzyCompare(scale, m_scale)) return;
    m_scale = scale;
    m_imageDirty = true;
    computeLayout();
    update();
}

void GameCanvas::stopWinAnimation() {
    if (m_owner) m_owner->stopWinAnimation();
}

void GameCanvas::computeLayout() {
    computeCardRects();
    computeLegalDestHighlights();
    recomputeBoardHeight();
    m_physicalSize = scaledSize();
    resize(m_physicalSize);
}

void GameCanvas::recomputeBoardHeight() {
    // Floor at 420 (logical base height)
    int newH = qMax(420, TABLEAU_TOP + CARD_H + 12);
    int bottom = 0;
    for (int c = 0; c < 7; ++c) {
        int cnt = cardRects.count(c);
        if (cnt > 0) {
            // Top card (index 0) has the highest y/bottom in top-first stacking
            bottom = qMax(bottom, cardRects.get(c, 0).bottom());
        }
    }
    newH = qMax(newH, bottom + 1 + 12);
    if (newH != logicalBoardH) {
        logicalBoardH = newH;
        computeCardRects();
        m_physicalSize = scaledSize();
    }
}

void GameCanvas::computeCardRects() {
    cardRects.clear();
    if (!gameGS) return;

    stockRect = QRect(STOCK_X, STOCK_TOP, CARD_W, CARD_H);
    wasteRect = QRect(WASTE_X, STOCK_TOP, CARD_W, CARD_H);
    foundations[0] = QRect(FOUND_X1, FOUND_TOP, CARD_W, CARD_H);
    foundations[1] = QRect(FOUND_X2, FOUND_TOP, CARD_W, CARD_H);
    foundations[2] = QRect(FOUND_X3, FOUND_TOP, CARD_W, CARD_H);
    foundations[3] = QRect(FOUND_X4, FOUND_TOP, CARD_W, CARD_H);

    for (int c = 0; c < 7; ++c) {
        tableaux[c] = QRect(TABLEAU_X0 + c * TABLEAU_COL_SPACING, TABLEAU_TOP, CARD_W, CARD_H);
        const auto& pile = gameGS->tableau()[c];
        int cnt = pile.count();
        cardRects.resize(c, cnt);
        // Top-first: index 0 = TOP (highest y), index cnt-1 = DEEPEST (lowest y=116)
        // Place deepest first at y=116, then go upward with cumulative gaps
        int y = TABLEAU_TOP; // 116 - deepest card
        cardRects.set(c, cnt - 1, QRect(tableaux[c].x(), y, CARD_W, CARD_H));
        for (int i = cnt - 2; i >= 0; --i) {
            // Gap based on the DEEPER card (the one we just placed, at i+1)
            int gap = pile.allCards()[i + 1].faceUp ? FACE_UP_OVERLAP : FACE_DOWN_OVERLAP;
            y += gap;
            cardRects.set(c, i, QRect(tableaux[c].x(), y, CARD_W, CARD_H));
        }
    }

    for (int c = 0; c < 7; ++c) {
        int cnt = cardRects.count(c);
        pileBounds[c] = cnt == 0 ? tableaux[c] : cardRects.get(c, 0);
        for (int i = 1; i < cnt; ++i)
            pileBounds[c] = pileBounds[c].united(cardRects.get(c, i));
    }
}

void GameCanvas::computeLegalDestHighlights() {
    legalDestHighlights.resize(13); // 0=stock, 1=waste, 2..8=tableau, 9..12=foundation
    for (int i = 0; i < 13; ++i) legalDestHighlights[i].pileIdx = -1;
    
    // Only compute while dragging, use ONLY engine canMove for ALL canonical targets 2..12
    if (!dragging || !gameGS || dragPreviewSrcPile < 0) return;
    
    // Check all 11 potential drop targets (tableau 2..8, foundation 9..12)
    for (int target = 2; target <= 12; ++target) {
        if (target == dragPreviewSrcPile) continue; // Same pile: not a valid drop
        if (gameGS->canMove(dragPreviewSrcPile, dragPreviewCardIdx, target)) {
            legalDestHighlights[target].pileIdx = 0;
        }
    }
}

void GameCanvas::renderLogical(QPainter& p) {
    // Double-check gameGS is still valid (it may change between calls)
    if (!gameGS || !gameGS->tableau().data()) {
        p.fillRect(rect(), QColor(0x1B, 0x5E, 0x20));
        return;
    }

    // Safety: if board dimensions are invalid, just draw green background
    if (logicalBoardW <= 0 || logicalBoardH <= 0) {
        p.fillRect(rect(), QColor(0x1B, 0x5E, 0x20));
        return;
    }

    p.fillRect(rect(), QColor(0x1B, 0x5E, 0x20));

    // Draw foundation slots
    for (int i = 0; i < 4; ++i)
        CardPainter::paintFoundationSlot(p, foundations[i]);

    // Draw stock and waste
    if (gameGS->stock().isEmpty()) {
        CardPainter::paintTable(p, stockRect);
    } else {
        CardPainter::paintStockCard(p, stockRect);
    }

    // Draw waste fan: use engine wastePacketVisible() for count
    const auto& waste = gameGS->waste();
    int wasteCount = visibleWasteCount();
    wasteFanCount = wasteCount;
    for (int i = wasteCount - 1; i >= 0; --i) {
        const Card& card = waste.allCards()[i];
        QRect cr = wasteRect;
        cr.translate((wasteCount - 1 - i) * 16, 0);
        CardPainter::paintCard(p, card, cr);
    }

    // Draw foundations with cards
    for (int i = 0; i < 4; ++i) {
        const auto& pile = gameGS->foundations()[i];
        if (!pile.isEmpty()) {
            Card top = pile.topCard();
            CardPainter::paintCard(p, top, foundations[i]);
        }
    }

    // Draw tableau: deepest (n-1) to top (0), hidden->paintCardBack
    for (int c = 0; c < 7; ++c) {
        const auto& pile = gameGS->tableau()[c];
        for (int i = pile.count() - 1; i >= 0; --i) {
            const Card& card = pile.allCards()[i];
            QRect cr = cardRects.get(c, i);
            if (!cr.isEmpty()) {
                bool selected = dragging && dragPreviewSrcPile == c + 2 && dragPreviewCardIdx <= i;
                if (!card.faceUp) {
                    CardPainter::paintCardBack(p, cr);
                } else {
                    CardPainter::paintCard(p, card, cr, selected);
                }
            }
        }
    }

    // Draw legal highlights (ensure vector is sized)
    if (legalDestHighlights.size() < 13) computeLegalDestHighlights();
    // Highlight tableau piles 2..8
    for (int c = 0; c < 7; ++c) {
        int pileId = c + 2; // canonical ID for tableau
        if (pileId < (int)legalDestHighlights.size() && legalDestHighlights[pileId].pileIdx >= 0) {
            QRect hr = pileBounds[c];
            hr.adjust(-2, -2, 2, 2);
            p.setPen(QPen(QColor(0xFF, 0xFF, 0x00), 3));
            p.setBrush(Qt::NoBrush);
            p.drawRect(hr);
        }
    }
    // Highlight foundation piles 9..12
    for (int f = 0; f < 4; ++f) {
        int pileId = 9 + f;
        if (pileId < (int)legalDestHighlights.size() && legalDestHighlights[pileId].pileIdx >= 0) {
            QRect hr = foundations[f];
            hr.adjust(-2, -2, 2, 2);
            p.setPen(QPen(QColor(0xFF, 0xFF, 0x00), 3));
            p.setBrush(Qt::NoBrush);
            p.drawRect(hr);
        }
    }

    // Draw drag preview: omit originals, draw at dragCurrentPos
    if (dragging && showDragPreview && dragPreviewSrcPile >= 1) {
        QPoint logicalDragPos = physicalToLogical(dragCurrentPos);
        if (dragPreviewSrcPile == 1) {
            // Waste source: only top card (index 0)
            const auto& waste = gameGS->waste();
            if (!waste.isEmpty()) {
                Card card = waste.topCard();
                // Shared geometry helper: identical rect as paint and hit-test
                QRect cr = topWasteRect();
                QPoint offset = logicalDragPos - cr.topLeft();
                QRect dr = cr.translated(offset);
                p.save();
                p.setOpacity(0.7);
                CardPainter::paintCard(p, card, dr);
                p.restore();
            }
        } else if (dragPreviewSrcPile >= 2 && dragPreviewSrcPile <= 8) {
            // Tableau source: prefix [0..cardIdx]
            int col = dragPreviewSrcPile - 2;
            const auto& pile = gameGS->tableau()[col];
            int cnt = pile.count();
            if (cnt > 0 && dragPreviewCardIdx >= 0) {
                int startIdx = dragPreviewCardIdx;
                // Compute ONE delta outside prefix loop
                QPoint delta = logicalDragPos - cardRects.get(col, startIdx).topLeft();
                // Draw prefix from deepest to top (natural overlap order)
                for (int i = cnt - 1; i >= 0; --i) {
                    if (i > startIdx) continue;
                    const Card& card = pile.allCards()[i];
                    QRect cr = cardRects.get(col, i);
                    QRect dr = cr.translated(delta);
                    if (!card.faceUp) {
                        CardPainter::paintCardBack(p, dr);
                    } else {
                        CardPainter::paintCard(p, card, dr);
                    }
                }
            }
        } else if (dragPreviewSrcPile >= 9 && dragPreviewSrcPile <= 12) {
            // Foundation source: top card only
            int fIdx = dragPreviewSrcPile - 9;
            const auto& fPile = gameGS->foundations()[fIdx];
            if (!fPile.isEmpty()) {
                Card card = fPile.topCard();
                QRect cr = foundations[fIdx];
                QPoint offset = logicalDragPos - cr.topLeft();
                QRect dr = cr.translated(offset);
                p.save();
                p.setOpacity(0.7);
                CardPainter::paintCard(p, card, dr);
                p.restore();
            }
        }
    }

    // Paint win animation sprites AFTER drag preview, BEFORE finishing logical image
    if (m_owner && m_owner->isWinAnimationRunning()) {
        for (auto& wc : m_owner->m_winCards) {
            if (!wc.active) continue;
            CardPainter::paintCard(p, wc.card, QRect(wc.pos, QSize(64, 88)));
        }
    }
}

int GameCanvas::findPileAtPoint(QPoint pos) const {
    if (!gameGS) return -1;

    // Check foundations first (canonical IDs 9..12)
    for (int i = 0; i < 4; ++i) {
        if (foundations[i].contains(pos)) return 9 + i;
    }

    // Check waste (canonical ID 1) - only top rect is selectable
    if (!gameGS->waste().isEmpty()) {
        if (topWasteRect().contains(pos)) return 1;
    }

    // Check stock (canonical ID 0) - always check rect regardless of empty state (engine handles recycle)
    if (stockRect.contains(pos)) return 0;

    // Check tableau (canonical IDs 2..8)
    for (int c = 0; c < 7; ++c) {
        if (pileBounds[c].contains(pos)) return c + 2;
    }

    return -1;
}

int GameCanvas::findCardInPile(int pileIdx, QPoint pos) const {
    // pileIdx must be canonical (2..8 for tableau)
    if (pileIdx < 2 || pileIdx > 8 || !gameGS) return 0;
    int col = pileIdx - 2;
    const auto& pile = gameGS->tableau()[col];
    int cnt = pile.count();
    // Hit top->deepest: index 0 first, reject hidden (faceDown)
    for (int i = 0; i < cnt; ++i) {
        QRect cr = cardRects.get(col, i);
        if (!cr.isEmpty() && cr.contains(pos)) {
            // Hidden cards are not selectable
            if (!pile.allCards()[i].faceUp) return -1;
            return i;
        }
    }
    return cnt > 0 ? 0 : -1;
}

void GameCanvas::mousePressEvent(QMouseEvent* event) {
    // Stop win animation on left click before gameActive guard
    if (event->button() == Qt::LeftButton && m_owner && m_owner->isWinAnimationRunning()) {
        m_owner->stopWinAnimation();
        event->accept();
        return;
    }
    if (!gameGS || !m_owner->isGameActive()) return;

    QPoint lp = physicalToLogical(event->pos());
    int pile = findPileAtPoint(lp);

    // Stock click -> draw (canonical ID 0) - engine handles recycle even if stock empty
    if (pile == 0) {
        emit drawRequested();
        return;
    }
    
    // Also accept stock click when stock is empty but waste is nonempty (recycle path)
    if (!gameGS->stock().isEmpty() || gameGS->waste().isEmpty()) {
        // Already handled above or stock not empty
    } else {
        // Stock empty but waste nonempty - still emit drawRequested for recycle
        // This is handled by the pile==0 check above; findPileAtPoint returns 0 only if stock rect contains pos
    }

    // Waste click -> drag top card or draw from stock (canonical ID 1)
    if (pile == 1) {
        const auto& waste = gameGS->waste();
        if (!waste.isEmpty()) {
            // Start drag from waste top card (index 0)
            dragging = true;
            dragPreviewSrcPile = 1;
            dragPreviewCardIdx = 0;
            dragStartPos = event->pos();
            dragCurrentPos = event->pos();
            computeLegalDestHighlights();
            showDragPreview = true;
            m_imageDirty = true;
            update();
            return;
        }
        // Empty waste area -> draw from stock
        emit drawRequested();
        return;
    }

    // Foundation click -> drag if card exists, else auto-move
    if (pile >= 9) {
        int fIdx = pile - 9;
        const auto& pileRef = gameGS->foundations()[fIdx];
        if (!pileRef.isEmpty()) {
            // Start drag from foundation
            dragging = true;
            dragPreviewSrcPile = pile;
            dragPreviewCardIdx = 0; // top card
            dragStartPos = event->pos();
            dragCurrentPos = event->pos();
            computeLegalDestHighlights();
            showDragPreview = true;
            update();
            return;
        }
        doAutoMoveToFoundation(lp);
        return;
    }

    // Tableau drag (canonical IDs 2..8)
    if (pile >= 2 && pile <= 8) {
        int ci = findCardInPile(pile, lp);
        if (ci >= 0) {
            dragging = true;
            dragPreviewSrcPile = pile;
            dragPreviewCardIdx = ci;
            dragStartPos = event->pos();
            dragCurrentPos = event->pos();
            computeLegalDestHighlights();
            showDragPreview = true;
            update();
        }
    }
}

void GameCanvas::mouseMoveEvent(QMouseEvent* event) {
    if (!dragging || !gameGS) return;

    dragCurrentPos = event->pos();
    showDragPreview = true;
    m_imageDirty = true;
    computeLegalDestHighlights();

    QPoint lp = physicalToLogical(event->pos());

    // Check each tableau pile for legal drop (canonical indices 2..8)
    for (int c = 0; c < 7; ++c) {
        int pileId = c + 2;
        if (pileId != dragPreviewSrcPile && isLegalDropTarget(pileId, dragPreviewCardIdx, lp)) {
            legalDestHighlights[pileId].pileIdx = 0;
        } else {
            legalDestHighlights[pileId].pileIdx = -1;
        }
    }

    update();
}

void GameCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if (!dragging) return;

    // Save source BEFORE clearing (signal emission may access drag state)
    const int srcPile = dragPreviewSrcPile;
    const int srcIdx = dragPreviewCardIdx;
    
    // Clear drag state immediately
    dragging = false;
    showDragPreview = false;
    dragPreviewSrcPile = -1;
    dragPreviewCardIdx = -1;

    if (!gameGS) {
        m_imageDirty = true;
        update();
        return;
    }

    QPoint lp = physicalToLogical(event->pos());
    int dstPile = findPileAtPoint(lp);

    // Validate and emit with SAVED src values (canMove expects canonical IDs)
    bool didMove = false;
    if (dstPile >= 2 && dstPile <= 12) {
        if (gameGS->canMove(srcPile, srcIdx, dstPile)) {
            emit cardMoved(srcPile, srcIdx, dstPile);
            didMove = true;
        }
    }

    // Clear highlights and invalidate (after signal, model may have changed)
    for (int i = 0; i < 13; ++i) legalDestHighlights[i].pileIdx = -1;
    if (!didMove) m_imageDirty = true;
    update();
}

void GameCanvas::mouseDoubleClickEvent(QMouseEvent* event) {
    if (!gameGS || !m_owner->isGameActive()) return;
    doAutoMoveToFoundation(physicalToLogical(event->pos()));
}

void GameCanvas::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    m_physicalSize = scaledSize();
    if (m_logicalImage.isNull()) return;
    update();
}

void GameCanvas::leaveEvent(QEvent* event) {
    QWidget::leaveEvent(event);
    if (dragging) {
        dragging = false;
        showDragPreview = false;
        dragPreviewSrcPile = -1; // canonical negative sentinel
        dragPreviewCardIdx = -1;
        for (int i = 0; i < 13; ++i) legalDestHighlights[i].pileIdx = -1;
        m_imageDirty = true;
        update();
    }
}

void GameCanvas::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        if (dragging) {
            dragging = false;
            showDragPreview = false;
            dragPreviewSrcPile = -1;
            dragPreviewCardIdx = -1;
            for (int i = 0; i < 13; ++i) legalDestHighlights[i].pileIdx = -1;
            m_imageDirty = true;
            update();
            event->accept();
            return;
        }
        if (m_owner && m_owner->isWinAnimationRunning()) {
            m_owner->stopWinAnimation();
            event->accept();
            return;
        }
    }
    QWidget::keyPressEvent(event);
}

void GameCanvas::doAutoMoveToFoundation(QPoint pos) {
    if (!gameGS) return;

    int pile = findPileAtPoint(pos);
    int selectedIdx = 0;

    // Waste (canonical ID 1): valid top card at index 0
    if (pile == 1) {
        const auto& waste = gameGS->waste();
        if (!waste.isEmpty()) {
            selectedIdx = 0;
            for (int f = 0; f < 4; ++f) {
                if (gameGS->canMove(pile, selectedIdx, 9 + f)) {
                    emit cardMoved(pile, selectedIdx, 9 + f);
                    return;
                }
            }
        }
    }
    // Tableau (canonical ID 2..8): only top-0 index faceup
    else if (pile >= 2 && pile <= 8) {
        selectedIdx = 0; // always try top-0
        int col = pile - 2;
        const auto& tp = gameGS->tableau()[col];
        if (tp.count() > 0 && tp.allCards()[0].faceUp) {
            for (int f = 0; f < 4; ++f) {
                if (gameGS->canMove(pile, selectedIdx, 9 + f)) {
                    emit cardMoved(pile, selectedIdx, 9 + f);
                    return;
                }
            }
        }
    }
}

bool GameCanvas::isLegalDropTarget(int dstPile, int cardIdx, QPoint pos) const {
    // dstPile is canonical: 2..8 for tableau, 9..12 for foundation
    if (!gameGS || dstPile < 2) return false;
    // Simple: return gameGS->canMove(savedSrc, selectedIdx, pile) valid range
    // NO manual isEmpty logic, every hint all and only engine legal
    return gameGS->canMove(dragPreviewSrcPile, cardIdx, dstPile);
}

QPoint GameCanvas::logicalToPhysical(QPoint lp) const {
    return lp * m_scale;
}

QPoint GameCanvas::physicalToLogical(QPoint pp) const {
    return QPoint(int(pp.x() / m_scale), int(pp.y() / m_scale));
}

void GameCanvas::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    ++m_paintCount;

    if (m_imageDirty) {
        if (logicalBoardW > 0 && logicalBoardH > 0) {
            m_logicalImage = QImage(logicalBoardW, logicalBoardH, QImage::Format_RGB32);
            m_logicalImage.fill(Qt::transparent);
            QPainter p(&m_logicalImage);
            CardPainter::paintTable(p, QRect(0, 0, logicalBoardW, logicalBoardH));
            if (gameGS) {
                renderLogical(p);
            }
            p.end();
        }
        m_imageDirty = false;
    }

    if (m_logicalImage.isNull()) return;

    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    p.setRenderHint(QPainter::Antialiasing, false);

    QSize sz = m_physicalSize;
    if (sz.width() <= 0 || sz.height() <= 0)
        sz = m_logicalImage.size();

    // Scale with nearest neighbor
    QImage scaled = m_logicalImage.scaled(sz, Qt::KeepAspectRatioByExpanding, Qt::FastTransformation);
    p.drawImage(0, 0, scaled);
    p.end();
}

// ============================================================
// GameStatusBar implementation
// ============================================================
GameStatusBar::GameStatusBar(GameWindow* parent) : QStatusBar(parent) {
    timerLabel_ = new QLabel("00:00", this);
    scoreLabel_ = new QLabel("Score: 0", this);
    movesLabel_ = new QLabel("Moves: 0", this);
    stockLabel_ = new QLabel("", this);
    gameStatusLabel_ = new QLabel("", this);

    timerLabel_->setMinimumWidth(80);
    scoreLabel_->setMinimumWidth(120);
    movesLabel_->setMinimumWidth(120);
    stockLabel_->setMinimumWidth(100);

    addWidget(timerLabel_);
    addWidget(scoreLabel_);
    addWidget(movesLabel_);
    addWidget(stockLabel_);
    addWidget(new QWidget(), 1);
    addWidget(gameStatusLabel_);
}

void GameStatusBar::updateInfo(int score, int moves, int elapsed, int stockCards, bool gameActive, bool won) {
    timerLabel_->setText(QString("%1:%2").arg(elapsed / 60, 2, 10, QChar('0'))
                         .arg(elapsed % 60, 2, 10, QChar('0')));
    scoreLabel_->setText(tr("Score: %1").arg(score));
    movesLabel_->setText(tr("Moves: %1").arg(moves));
    stockLabel_->setText(tr("Stock: %1").arg(stockCards));
    if (won) {
        gameStatusLabel_->setText(tr("Won"));
    } else if (gameActive) {
        gameStatusLabel_->setText(tr("Playing"));
    } else {
        gameStatusLabel_->setText("");
    }
}

// ============================================================
// StatsDialog implementation
// ============================================================
StatsDialog::StatsDialog(StatsManager* mgr, Timer* timer, QWidget* parent)
    : QDialog(parent), statsMgr_(mgr), gameTimer_(timer) {
    setupUI();
}

void StatsDialog::setupUI() {
    setWindowTitle(tr("Statistics"));
    setModal(true);

    formLayout_ = new QFormLayout(this);

    gamesPlayedLabel_ = new QLabel();
    gamesWonLabel_ = new QLabel();
    winRateLabel_ = new QLabel();
    bestTimeLabel_ = new QLabel();
    bestScoreLabel_ = new QLabel();
    currentScoreLabel_ = new QLabel();
    currentElapsedLabel_ = new QLabel();

    resetButton_ = new QPushButton(tr("Reset statistics…"));
    closeButton_ = new QPushButton(tr("Close"));

    formLayout_->addRow(tr("Games played:"), gamesPlayedLabel_);
    formLayout_->addRow(tr("Games won:"), gamesWonLabel_);
    formLayout_->addRow(tr("Win rate:"), winRateLabel_);
    formLayout_->addRow(tr("Best time:"), bestTimeLabel_);
    formLayout_->addRow(tr("Best score:"), bestScoreLabel_);
    formLayout_->addRow(tr("Current score:"), currentScoreLabel_);
    formLayout_->addRow(tr("Current time:"), currentElapsedLabel_);

    auto* btnLayout = new QHBoxLayout;
    btnLayout->addWidget(resetButton_);
    btnLayout->addWidget(closeButton_);
    formLayout_->addRow(btnLayout);

    connect(resetButton_, &QPushButton::clicked, this, &StatsDialog::resetRequested);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::accept);
}

void StatsDialog::showStats(const StatsManager::Stats& s, int elapsed, int score) {
    gamesPlayedLabel_->setText(QString::number(s.gamesPlayed));
    gamesWonLabel_->setText(QString::number(s.gamesWon));
    double r = s.gamesPlayed > 0 ? 100.0 * s.gamesWon / s.gamesPlayed : 0.0;
    winRateLabel_->setText(QString("%1%").arg(r, 0, 'f', 1));
    bestTimeLabel_->setText(QString("%1:%2").arg(s.bestTime / 60, 2, 10, QChar('0'))
                            .arg(s.bestTime % 60, 2, 10, QChar('0')));
    bestScoreLabel_->setText(QString::number(s.bestScore));
    currentScoreLabel_->setText(QString::number(score));
    currentElapsedLabel_->setText(QString("%1:%2").arg(elapsed / 60, 2, 10, QChar('0'))
                                  .arg(elapsed % 60, 2, 10, QChar('0')));
}

void StatsDialog::setLanguage(const QString& lang) {
    currentLang = lang;
    // No hardcoded Swedish — all derived from tr() source texts
    // setWindowTitle(tr("Statistics")) and button tr() calls handled by retranslate()
}

void StatsDialog::retranslate() {
    // Always use exact English source texts from setupUI, derive translation via tr()
    // No hardcoded Swedish strings — translator fills TS
    setWindowTitle(tr("Statistics"));
    resetButton_->setText(tr("Reset statistics…"));
    closeButton_->setText(tr("Close"));

    // Retranslate all 7 field labels via QFormLayout::labelForField
    // Exact source texts matching setupUI: "Games played:", "Games won:", "Win rate:",
    // "Best time:", "Best score:", "Current score:", "Current time:"
    const char* fields[] = {
        "Games played:", "Games won:", "Win rate:", "Best time:",
        "Best score:", "Current score:", "Current time:"
    };
    QLabel* labels[] = {
        gamesPlayedLabel_, gamesWonLabel_, winRateLabel_, bestTimeLabel_,
        bestScoreLabel_, currentScoreLabel_, currentElapsedLabel_
    };
    for (int i = 0; i < 7; ++i) {
        if (auto* label = qobject_cast<QLabel*>(formLayout_->labelForField(labels[i]))) {
            label->setText(tr(fields[i]));
        }
    }
}

void StatsDialog::refresh() {
    if (statsMgr_ && gameTimer_) {
        StatsManager::Stats s = statsMgr_->loadStats();
        int elapsed = gameTimer_->elapsedSeconds();
        // Live current score from parent GameWindow (NOT zero, preserves deal state)
        int score = 0;
        if (parent()) {
            GameWindow* gw = qobject_cast<GameWindow*>(parent());
            if (gw) score = gw->getCurrentScore();
        }
        showStats(s, elapsed, score);
    }
}

// ============================================================
// GameWindow implementation
// ============================================================
GameWindow::GameWindow(QWidget* parent) : QMainWindow(parent), appTranslator(nullptr), m_winAnimTimer(nullptr) {
    // Load card back preference: validate 0<=raw<4 else default 0, persist normalized
    QSettings s("Solitaire", "solitaire");
    int rawBackId = s.value("card/back/id", 0).toInt();
    int safeBackId = (rawBackId >= 0 && rawBackId < 4) ? rawBackId : 0;
    m_cardBackId = static_cast<CardBackId>(safeBackId);
    CardPainter::setPreferredBack(m_cardBackId);
    if (rawBackId != safeBackId) s.setValue("card/back/id", safeBackId);

    setupUI();
    gameState.newGame(3);
    gameActive = true;
    canvas->setGameState(&gameState);
    // Call EXACT ONCE for initial deal (newGame already calls 1 per deal)
    statsManager.gameStarted();
    updateStats();

    // Restore saved geometry/scale/language AFTER initial layout
    if (s.contains("window/size")) resize(s.value("window/size").toSize());
    if (s.contains("window/pos")) move(s.value("window/pos").toPoint());
    double savedScale = s.value("window/scale", 1.0).toDouble();
    // Saved-input validation: only the five exact supported scales are
    // accepted; unsupported (e.g. 1.25), non-finite or malformed values
    // normalize to exactly 1.0. Valid values persist unchanged.
    m_scale = normalizeSavedScale(savedScale);
    canvas->setScale(m_scale);
    s.setValue("window/scale", m_scale);
    QString savedLang = s.value("window/language", QLocale::system().name().left(2)).toString();
    if (savedLang == "sv") setLanguage("sv"); else setLanguage("en");

    if (actionUndo) actionUndo->setEnabled(gameState.undoStackSize() > 0);

    // Start timer
    gameTimer.start();
    // Use a separate timer for periodic UI updates during gameplay
    auto* updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, [this]() {
        if (gameActive) updateStats();
    });
    updateTimer->start(1000);  // Update every second
}

void GameWindow::setupUI() {
    setWindowTitle(tr("Solitaire"));

    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    setupMenus();

    scrollArea = new QScrollArea(this);
    canvas = new GameCanvas(this);
    canvas->setLogicalBoardSize(GameCanvas::LOGICAL_BOARD_W, GameCanvas::LOGICAL_BOARD_H);
    scrollArea->setWidget(canvas);
    scrollArea->setWidgetResizable(false);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setFrameShape(QFrame::NoFrame);
    layout->addWidget(scrollArea);

    setupStatusBar();

    connect(canvas, &GameCanvas::drawRequested, this, &GameWindow::drawFromStock);
    connect(canvas, &GameCanvas::cardMoved, this, [this](int s, int i, int d) {
        doMove(s, i, d);
    });

    m_winAnimTimer = new QTimer(this);
    connect(m_winAnimTimer, &QTimer::timeout, this, &GameWindow::winAnimationFrame);

    // Esc shortcut: Application/WindowShortcut so it works when QScrollArea/focus/button has focus
    auto* escShortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    escShortcut->setContext(Qt::WindowShortcut);
    connect(escShortcut, &QShortcut::activated, this, [this]() {
        if (m_winAnimRunning) {
            stopWinAnimation();
        } else {
            // Cancel canvas drag states
            if (canvas && canvas->dragging) {
                canvas->dragging = false;
                canvas->showDragPreview = false;
                canvas->dragPreviewSrcPile = -1;
                canvas->dragPreviewCardIdx = -1;
                for (int i = 0; i < 13; ++i) canvas->legalDestHighlights[i].pileIdx = -1;
                canvas->m_imageDirty = true;
                canvas->update();
            }
        }
    });
    // Space shortcut: actual engine drawFromStock (handles 0 recycle)
    auto* spaceShortcut = new QShortcut(QKeySequence(Qt::Key_Space), this);
    spaceShortcut->setContext(Qt::WindowShortcut);
    connect(spaceShortcut, &QShortcut::activated, this, &GameWindow::drawFromStock);
}

void GameWindow::setupMenus() {
    // Clear any existing menus to allow full rebuild on language change
    menuBar()->clear();

    // File menu
    auto* fm = menuBar()->addMenu(tr("&File"));
    fm->setObjectName("menFile");
    auto* ng1 = fm->addAction(tr("New Game (Draw 1)"));
    ng1->setObjectName("actNewGame1");
    ng1->setShortcut(QKeySequence("Ctrl+N"));
    connect(ng1, &QAction::triggered, this, [this]() { newGame(1); });

    auto* ng3 = fm->addAction(tr("New Game (Draw 3)"));
    ng3->setObjectName("actNewGame3");
    ng3->setShortcut(QKeySequence("Ctrl+Shift+N"));
    connect(ng3, &QAction::triggered, this, [this]() { newGame(3); });

    auto* ua = fm->addAction(tr("&Undo"));
    ua->setObjectName("actUndo");
    ua->setShortcut(QKeySequence("Ctrl+Z"));
    actionUndo = ua;
    connect(ua, &QAction::triggered, this, [this]() { undoMove(); });

    fm->addSeparator();
    auto* ea = fm->addAction(tr("E&xit"));
    ea->setObjectName("actExit");
    ea->setShortcut(QKeySequence("Ctrl+Q"));
    connect(ea, &QAction::triggered, this, [this]() { close(); });

    // Game menu
    auto* gm = menuBar()->addMenu(tr("&Game"));
    gm->setObjectName("menGame");
    auto* st = gm->addAction(tr("&Statistics"));
    st->setObjectName("actStatistics");
    connect(st, &QAction::triggered, this, &GameWindow::showStats);
    auto* sa = gm->addAction(tr("S&top Win Animation"));
    sa->setObjectName("actStopWinAnim");
    connect(sa, &QAction::triggered, this, &GameWindow::stopWinAnimation);

    // View/Options menu for scale
    auto* vm = menuBar()->addMenu(tr("&View"));
    vm->setObjectName("menView");
    QActionGroup* scaleGroup = new QActionGroup(this);
    scaleGroup->setExclusive(true);
    for (int i = 0; i < 5; ++i) {
        double scale = 1.0 + i * 0.5;
        QAction* a = vm->addAction(tr("Scale %1").arg(scale, 0, 'f', 1));
        a->setObjectName(QString("actScale%1").arg(i));
        a->setCheckable(true);
        a->setData(scale);
        a->setActionGroup(scaleGroup);
        connect(a, &QAction::triggered, this, [this, scale]() { setCurrentScale(scale); });
    }

    setupCardBackMenu();

    // Help menu
    auto* hm = menuBar()->addMenu(tr("&Help"));
    hm->setObjectName("menHelp");
    auto* ru = hm->addAction(tr("&Rules"));
    ru->setObjectName("actRules");
    connect(ru, &QAction::triggered, this, &GameWindow::showHelp);
    auto* ab = hm->addAction(tr("&About"));
    ab->setObjectName("actAbout");
    connect(ab, &QAction::triggered, this, &GameWindow::showAbout);

    // Language menu
    auto* lm = menuBar()->addMenu(tr("&Language"));
    lm->setObjectName("menLang");
    actionLangEnglish = lm->addAction(tr("English"));
    actionLangEnglish->setObjectName("actEnglish");
    actionLangSwedish = lm->addAction(tr("Svenska"));
    actionLangSwedish->setObjectName("actSwedish");
    connect(actionLangEnglish, &QAction::triggered, this, [this]() { setLanguage("en"); });
    connect(actionLangSwedish, &QAction::triggered, this, [this]() { setLanguage("sv"); });
}

void GameWindow::setupCardBackMenu() {
    auto* bm = menuBar()->addMenu(QCoreApplication::translate("GameWindow", "Card Back"));
    bm->setObjectName("menCardBack");

    QActionGroup* backGroup = new QActionGroup(this);
    backGroup->setExclusive(true);

    for (int i = 0; i < 4; ++i) {
        QAction* a = new QAction(QCoreApplication::translate("GameWindow", BACK_NAMES_EN[i]), this);
        a->setObjectName(QString("actCardBack%1").arg(i + 1));
        a->setCheckable(true);
        a->setData(i);
        a->setChecked(m_cardBackId == static_cast<CardBackId>(i));
        backGroup->addAction(a);
        bm->addAction(a);

        connect(a, &QAction::triggered, this, [this, i]() {
            canvas->stopWinAnimation();
            m_cardBackId = static_cast<CardBackId>(i);
            CardPainter::setPreferredBack(m_cardBackId);
            canvas->m_imageDirty = true;
            canvas->update();
            QSettings s("Solitaire", "solitaire");
            s.setValue("card/back/id", i);
        });
    }

    actionCardBack1 = bm->actions()[0];
    actionCardBack2 = bm->actions()[1];
    actionCardBack3 = bm->actions()[2];
    actionCardBack4 = bm->actions()[3];
}

void GameWindow::setupStatusBar() {
    statusBar_ = new GameStatusBar(this);
    setStatusBar(statusBar_);
}

void GameWindow::updateGame() {
    updateStats();
    checkWin();
}

// Helper: compare old vs new canvas scaled size and request geometry refit if changed
void GameWindow::notifyLayoutChanged() {
    if (!canvas) return;
    // Capture old scaled size before model refresh
    QSize oldSize = canvas->scaledSize();
    // Model refresh already done by caller (setGameState + computeLayout)
    QSize newSize = canvas->scaledSize();
    if (oldSize != newSize) {
        updateBoardGeometry();
    }
}

void GameWindow::updateStats() {
    int elapsed = gameTimer.elapsedSeconds();
    int score = gameState.getScore();
    int moves = gameState.getMoves();
    int stockCards = gameState.stock().count();
    if (statusBar_)
        statusBar_->updateInfo(score, moves, elapsed, stockCards, gameActive, gameState.isWon());
}

void GameWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    QSettings s("Solitaire", "solitaire");
    bool hasSize = s.contains("window/size");
    bool hasPos = s.contains("window/pos");
    bool hasGeom = s.contains("window/geometry");
    if (!hasSize && !hasPos && !hasGeom) {
        QTimer::singleShot(0, this, [this]() { updateBoardGeometry(); });
    } else {
        QTimer::singleShot(0, this, [this]() {
            QScreen* scr = this->screen();
            if (!scr) return;
            QRect avail = scr->availableGeometry();
            QRect outer = frameGeometry();
            QSize newSize = size();
            int frameW = qMax(0, outer.width() - newSize.width());
            int frameH = qMax(0, outer.height() - newSize.height());
            QSize maxC = QSize(qMax(1, avail.width() - frameW), qMax(1, avail.height() - frameH));
            if (newSize.width() > maxC.width() || newSize.height() > maxC.height()) {
                newSize = newSize.boundedTo(maxC);
                resize(newSize);
            }
            QRect o2 = frameGeometry();
            int dx = 0, dy = 0;
            if (o2.left() < avail.left()) dx = avail.left() - o2.left();
            else if (o2.right() > avail.right()) dx = avail.right() - o2.right();
            if (o2.top() < avail.top()) dy = avail.top() - o2.top();
            else if (o2.bottom() > avail.bottom()) dy = avail.bottom() - o2.bottom();
            if (dx != 0 || dy != 0) move(pos() + QPoint(dx, dy));
        });
    }
}

void GameWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    QSettings s("Solitaire", "solitaire");
    s.setValue("window/size", size());
    s.setValue("window/pos", pos());
    s.setValue("window/geometry", saveGeometry());
}

void GameWindow::updateBoardGeometry() {
    // Guard against recursion/auto-resize loops
    if (m_boardResizing) return;
    QScopedValueRollback<bool> guard(m_boardResizing, true);
    m_boardResizing = true;

    if (!isVisible()) return;

    QScreen* screen = this->screen();
    if (!screen) return;
    QRect avail = screen->availableGeometry();

    // Measure REAL frame chrome from actual geometry
    int frameW = qMax(0, frameGeometry().width() - width());
    int frameH = qMax(0, frameGeometry().height() - height());

    // Internal chrome = scrollArea frame + centralWidget contents margins + menu/status bar
    int internalChromeW = 2 * scrollArea->frameWidth() + centralWidget()->contentsMargins().left() + centralWidget()->contentsMargins().right();
    int internalChromeH = menuBar()->sizeHint().height() + statusBar()->sizeHint().height() + 2 * scrollArea->frameWidth() + centralWidget()->contentsMargins().top() + centralWidget()->contentsMargins().bottom();

    // Desired client = canvas scaled size + internal chrome
    QSize desiredClient = canvas->scaledSize() + QSize(internalChromeW, internalChromeH);

    // Max client = available geometry minus outer frame chrome
    QSize maxCLIENT = QSize(qMax(1, avail.width() - frameW), qMax(1, avail.height() - frameH));

    // Resize to desiredClient.boundedTo(maxCLIENT)
    resize(desiredClient.boundedTo(maxCLIENT));

    // After resize, clamp position
    QRect outer = frameGeometry();
    int dx = 0, dy = 0;
    if (outer.left() < avail.left()) dx = avail.left() - outer.left();
    else if (outer.right() > avail.right()) dx = avail.right() - outer.right();
    if (outer.top() < avail.top()) dy = avail.top() - outer.top();
    else if (outer.bottom() > avail.bottom()) dy = avail.bottom() - outer.bottom();
    if (dx != 0 || dy != 0) move(pos() + QPoint(dx, dy));
}

void GameWindow::newGame() {
    stopWinAnimation();
    gameState.newGame(drawCountMode);
    statsManager.gameStarted();
    canvas->setGameState(&gameState);
    notifyLayoutChanged();
    gameTimer.start();
    gameActive = true;
    updateStats();
    if (actionUndo) actionUndo->setEnabled(gameState.undoStackSize() > 0);
    canvas->m_imageDirty = true;
    canvas->update();
}

void GameWindow::newGame(int drawMode) {
    drawCountMode = drawMode;
    newGame();
}

void GameWindow::undoMove() {
    if (gameState.undoStackSize() > 0) {
        gameState.undo();
        canvas->setGameState(&gameState);
        notifyLayoutChanged();
        canvas->m_imageDirty = true;
        canvas->update();
        updateStats();
        if (actionUndo) actionUndo->setEnabled(gameState.undoStackSize() > 0);
    }
}

void GameWindow::drawFromStock() {
    if (!gameActive) return;
    // Engine handles: draw from stock OR recycle waste when stock empty
    if (gameState.stock().isEmpty() && gameState.waste().isEmpty()) return;
    gameState.drawFromStock();
    canvas->setGameState(&gameState);
    notifyLayoutChanged();
    canvas->m_imageDirty = true;
    canvas->update();
    updateStats();
    if (actionUndo) actionUndo->setEnabled(gameActive && gameState.undoStackSize() > 0);
}

void GameWindow::doMove(int srcPileIdx, int cardIdx, int dstPileIdx) {
    gameState.executeMove(srcPileIdx, cardIdx, dstPileIdx);
    canvas->setGameState(&gameState);
    notifyLayoutChanged();
    updateStats();
    if (actionUndo) actionUndo->setEnabled(gameState.undoStackSize() > 0);
    checkWin();
}

void GameWindow::checkWin() {
    if (!gameActive || !gameState.isWon()) return;
    gameActive = false;
    gameTimer.stop();
    statsManager.gameWon(gameTimer.elapsedSeconds(), gameState.getScore());
    if (actionUndo) actionUndo->setEnabled(false);
    updateStats();
    if (!m_winAnimRunning) startWinAnimation();
}

void GameWindow::startWinAnimation() {
    m_winAnimRunning = true;
    m_winCards.clear();
    int idx = 0;
    for (int f = 0; f < 4 && idx < 12; ++f) {
        const Pile& fp = gameState.foundations()[f];
        int c = fp.count();
        int e = qMin(3, c);
        for (int i = 0; i < e && idx < 12; ++i) {
            WinCard wc;
            wc.card = fp.allCards()[i];
            wc.active = true;
            wc.frames = 0;
            wc.maxFrames = 300;
            wc.pos = QPoint(40 + f * 40 + i * 20, 40 + i / 4 * 20);
            wc.rect = QRect(wc.pos, QSize(64, 88));
            wc.vel = QPoint(QRandomGenerator::global()->bounded(4) + 3, -(QRandomGenerator::global()->bounded(6) + 5));
            m_winCards.append(wc);
            idx++;
        }
    }
    while (m_winCards.size() < 12) {
        WinCard wc;
        // Find any non-empty foundation for fallback card
        const Pile* fallback = nullptr;
        for (int f = 0; f < 4; ++f) {
            if (!gameState.foundations()[f].isEmpty()) { fallback = &gameState.foundations()[f]; break; }
        }
        if (fallback && fallback->count() > 0) {
            wc.card = fallback->allCards()[m_winCards.size() % fallback->count()];
        } else {
            // Safe fallback: Ace of Spades (suit 0, rank 1)
            wc.card = Card(Card::Suit(0), Card::Rank(1));
        }
        wc.active = true;
        wc.frames = 0;
        wc.maxFrames = 300;
        wc.pos = QPoint(40 + m_winCards.size() * 10, 40);
        wc.rect = QRect(wc.pos, QSize(64, 88));
        wc.vel = QPoint(QRandomGenerator::global()->bounded(4) + 3, -(QRandomGenerator::global()->bounded(6) + 5));
        m_winCards.append(wc);
    }
    m_winAnimTimer->stop();
    m_winAnimTimer->start(20);
}

void GameWindow::stopWinAnimation() {
    if (m_winAnimTimer) m_winAnimTimer->stop();
    m_winAnimRunning = false;
    m_winCards.clear();
    canvas->m_imageDirty = true;
    canvas->update();
}

void GameWindow::winAnimationFrame() {
    // Horizontal bound uses LOGICAL WIDTH not height
    const int maxX = canvas->logicalBoardW - 64;
    const int floorY = canvas->logicalBoardHeight() - 88;
    const double bounceDamping = 0.65;
    for (auto& wc : m_winCards) {
        if (!wc.active) continue;
        wc.frames++;
        if (wc.frames >= wc.maxFrames) { wc.active = false; continue; }
        wc.vel.setY(wc.vel.y() + 1);
        wc.pos += wc.vel;
        // Floor bounce
        if (wc.pos.y() >= floorY) {
            wc.pos.setY(floorY);
            wc.vel.setY(-qMax(1, qRound(qAbs(wc.vel.y()) * bounceDamping)));
        }
        // X bounce: clamp 0..maxX, reverse on both sides
        if (wc.pos.x() < 0) { wc.pos.setX(0); wc.vel.setX(qAbs(wc.vel.x())); }
        else if (wc.pos.x() > maxX) { wc.pos.setX(maxX); wc.vel.setX(-qAbs(wc.vel.x())); }
    }
    bool allInactive = true;
    for (const auto& wc : m_winCards) { if (wc.active) { allInactive = false; break; } }
    if (allInactive) { stopWinAnimation(); return; }
    canvas->m_imageDirty = true;
    canvas->update();
}

void GameWindow::advanceWinAnimationFrame() {
    winAnimationFrame();
}

void GameWindow::resetStatsConfirm() {
    QMessageBox msg(this);
    msg.setWindowTitle(tr("Reset Statistics"));
    msg.setText(tr("Are you sure you want to reset all statistics?"));
    msg.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
    msg.setDefaultButton(QMessageBox::Cancel);
    msg.setEscapeButton(QMessageBox::Cancel);
    // Set button texts for translation (use Cancel enum name not No)
    msg.button(QMessageBox::Yes)->setText(tr("Reset"));
    msg.button(QMessageBox::Cancel)->setText(tr("Cancel"));
    const int answer = msg.exec();
    if (answer == QMessageBox::Yes) {
        statsManager.resetStats();
        if (statsDialog_) statsDialog_->refresh();
        updateStats();
    }
}

void GameWindow::showHelp() {
    QString rules = tr(
        "<h2>Solitaire Rules</h2>"
        "<p><b>Goal:</b> Move all cards to the four foundation piles (Ace→King, same suit).</p>"
        "<p><b>Draw mode:</b> Click stock to draw 1 or 3 cards (fan visible top 3). Recycle waste when stock empty.</p>"
        "<p><b>Tableau:</b> Build down in alternating colors. Empty columns accept any King. Flip hidden cards face-up.</p>"
        "<p><b>Foundation:</b> Only top card of waste/tableau/double-clicked pile may move. Foundation cards may be returned to tableau.</p>"
        "<p><b>Undo:</b> Reverses last move (blocked after winning). Ctrl+Z or menu.</p>"
        "<p><b>Scaling:</b> 5 exact scales (1.0–3.0, step 0.5). View menu or Ctrl+scroll. ScrollArea supports pan.</p>"
        "<p><b>Card Back:</b> 4 pixel-art back themes. Select via menu, persisted in settings.</p>"
        "<p><b>Statistics:</b> Games played/won, win rate, best time/score, current game score/time. Reset via dialog.</p>"
        "<p><b>Win animation:</b> Bouncing card sprites on completion. Click canvas or press Esc to stop.</p>"
        "<p><b>Keyboard:</b> Ctrl+N (draw 1), Ctrl+Shift+N (draw 3), Ctrl+Z (undo), Space (draw), Esc (stop animation/drag).</p>"
        "<p><b>Scoring:</b> Draw from stock 0 points, recycle non-empty waste to empty stock -20, waste to tableau +5, tableau to tableau 0, one card to foundation +10, foundation to tableau -15, reveal face-down card +5, undo restores previous score and move count.</p>"
    );
    QMessageBox::information(this, tr("Help"), rules);
}

void GameWindow::showAbout() {
    QString about = tr(
        "<h2>Harpan / Solitaire</h2>"
        "<p>Classic Klondike Solitaire with pixel-art card assets and win animation.</p>"
        "<p>Draw 3 or 1, undo, stats tracking, 5 scales, 4 card back themes.</p>"
        "<p>Original pixel card assets, no MS copy. Built with C++20 and Qt6 Widgets.</p>"
    );
    QMessageBox::about(this, tr("About"), about);
}

void GameWindow::showStats() {
    if (!statsDialog_) {
        statsDialog_ = new StatsDialog(&statsManager, &gameTimer, this);
        connect(statsDialog_, &StatsDialog::resetRequested, this, &GameWindow::resetStatsConfirm);
    }
    int elapsed = gameTimer.elapsedSeconds();
    int score = gameState.getScore();
    statsDialog_->showStats(statsManager.loadStats(), elapsed, score);
    statsDialog_->show();
    statsDialog_->raise();
    statsDialog_->activateWindow();
}

void GameWindow::wheelEvent(QWheelEvent* event) {
    if (event->modifiers() & Qt::ControlModifier) {
        // Ctrl+wheel: adjust scale
        double delta = event->angleDelta().y() > 0 ? SCALE_STEP : -SCALE_STEP;
        setCurrentScale(m_scale + delta);
        event->accept();
    } else {
        QMainWindow::wheelEvent(event);
    }
}

int GameWindow::getCurrentScore() const {
    return gameState.getScore();
}

void GameWindow::closeEvent(QCloseEvent* event) {
    QSettings s("Solitaire", "solitaire");
    s.setValue("window/geometry", saveGeometry());
    s.setValue("window/size", size());
    s.setValue("window/pos", pos());
    s.setValue("window/scale", m_scale);
    s.setValue("window/language", currentLang);
    QMainWindow::closeEvent(event);
}

void GameWindow::setLanguage(const QString& lang) {
    currentLang = lang;
    // Remove old translator, install Swedish if needed (English = no translator)
    if (appTranslator) {
        qApp->removeTranslator(appTranslator);
        delete appTranslator;
        appTranslator = nullptr;
    }
    if (lang == "sv") {
        appTranslator = new QTranslator(this);
        bool loaded = appTranslator->load(":/solitaire/translations/solitaire_sv.qm");
        if (loaded) {
            qApp->installTranslator(appTranslator);
        }
    }
    // Retranslate title bar
    setWindowTitle(tr("Solitaire"));
    // Retranslate stats dialog
    if (statsDialog_) {
        statsDialog_->setLanguage(lang);
        statsDialog_->retranslate();
    }
    // Retranslate all menus and actions by object name (stable keys, never substring)
    for (QMenu* menu : menuBar()->findChildren<QMenu*>()) {
        if (menu->objectName() == "menFile") menu->setTitle(tr("&File"));
        else if (menu->objectName() == "menGame") menu->setTitle(tr("&Game"));
        else if (menu->objectName() == "menView") menu->setTitle(tr("&View"));
        else if (menu->objectName() == "menHelp") menu->setTitle(tr("&Help"));
        else if (menu->objectName() == "menLang") menu->setTitle(tr("&Language"));
        else if (menu->objectName() == "menCardBack") menu->setTitle(tr("Card Back"));
        for (QAction* a : menu->actions()) {
            if (a->objectName() == "actNewGame1") a->setText(tr("New Game (Draw 1)"));
            else if (a->objectName() == "actNewGame3") a->setText(tr("New Game (Draw 3)"));
            else if (a->objectName() == "actUndo") a->setText(tr("&Undo"));
            else if (a->objectName() == "actExit") a->setText(tr("E&xit"));
            else if (a->objectName() == "actStatistics") a->setText(tr("&Statistics"));
            else if (a->objectName() == "actStopWinAnim") a->setText(tr("S&top Win Animation"));
            else if (a->objectName() == "actRules") a->setText(tr("&Rules"));
            else if (a->objectName() == "actAbout") a->setText(tr("&About"));
            else if (a->objectName() == "actEnglish") a->setText(tr("English"));
            else if (a->objectName() == "actSwedish") a->setText(tr("Svenska"));
            // Card back actions — retranslate by object name using QCoreApplication::translate
            else if (a->objectName() == "actCardBack1") a->setText(QCoreApplication::translate("GameWindow", BACK_NAMES_EN[0]));
            else if (a->objectName() == "actCardBack2") a->setText(QCoreApplication::translate("GameWindow", BACK_NAMES_EN[1]));
            else if (a->objectName() == "actCardBack3") a->setText(QCoreApplication::translate("GameWindow", BACK_NAMES_EN[2]));
            else if (a->objectName() == "actCardBack4") a->setText(QCoreApplication::translate("GameWindow", BACK_NAMES_EN[3]));
            // Scale actions — retranslate "Scale X.X"
            else if (a->objectName().startsWith("actScale")) {
                double scale = a->data().toDouble();
                a->setText(tr("Scale %1").arg(scale, 0, 'f', 1));
            }
        }
    }
    // Update check states
    if (actionLangEnglish) actionLangEnglish->setChecked(lang == "en");
    if (actionLangSwedish) actionLangSwedish->setChecked(lang == "sv");
    // Update scale check states in View menu (only current scale checked, others unchecked)
    for (QMenu* menu : menuBar()->findChildren<QMenu*>()) {
        if (menu->objectName() == "menView") {
            for (QAction* a : menu->actions()) {
                if (a->objectName().startsWith("actScale")) {
                    double scale = a->data().toDouble();
                    a->setChecked(qFuzzyCompare(scale, m_scale));
                }
            }
        }
    }
    // Retranslate status bar so won status updates immediately (not 1s delay)
    updateStats();
    // Redraw canvas for any translation-dependent rendering
    if (canvas) { canvas->m_imageDirty = true; canvas->update(); }
}

void GameWindow::setCurrentScale(double s) {
    m_scale = roundScale(s);
    canvas->setScale(m_scale);
    // Sync all 5 scale action checks using findChildren<QAction*>
    for (QAction* a : menuBar()->findChildren<QAction*>()) {
        if (a->objectName().startsWith("actScale")) {
            double scale = a->data().toDouble();
            a->setChecked(qFuzzyCompare(scale, m_scale));
        }
    }
    updateBoardGeometry();
}
