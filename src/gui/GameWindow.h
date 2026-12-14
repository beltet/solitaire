#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QDialog>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QStatusBar>
#include <QTranslator>
#include <QSettings>
#include <QTimer>
#include <QScrollArea>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QPainter>
#include <QMouseEvent>
#include <QRadioButton>
#include <QButtonGroup>
#include <QWheelEvent>
#include <QResizeEvent>
#include <QEvent>
#include <QPoint>
#include <QRect>
#include <QSize>
#include <QVector>
#include <QWidget>
#include <QFont>
#include <QCoreApplication>
#include <QScrollArea>
#include <QImage>

#include "CardPainter.h"
#include "../engine/GameEngine.h"
#include "../engine/Scorer.h"

// Forward declarations
class GameStatusBar;
class StatsDialog;

class GameWindow;
// ============================================================
// GameCanvas - Custom widget for rendering the game board
// Uses explicit GameWindow* owner (never casts QWidget parent).
// SINGLE logical image pipeline: render all at 1x onto QImage,
// then scale with FastTransformation to physical canvas size.
// Always renders full logical canvas; QScrollArea handles scrolling.
// ============================================================
class GameCanvas : public QWidget {
    Q_OBJECT

public:
    explicit GameCanvas(GameWindow* owner);

    void setGameState(GameState* gs);
    // Logical board size (base, unscaled)
    void setLogicalBoardSize(int w, int h);
    // Scale factor (1.0, 1.5, 2.0, 2.5, 3.0)
    void setScale(double scale);

    // Accessors for tests
    int logicalWidth() const { return logicalBoardW; }
    int logicalHeight() const { return logicalBoardH; }
    int logicalBoardHeight() const { return logicalBoardH; }
    double scale() const { return m_scale; }
    QSize scaledSize() const { return QSize(int(logicalBoardW * m_scale), int(logicalBoardH * m_scale)); }
    int paintCount() const { return m_paintCount; }

    // Legal destination highlight state (visible during drag)
    struct LegalHighlight {
        int pileIdx = -1;  // -1 = none
    };
    QVector<LegalHighlight> legalDestHighlights;
    // Draw-3 fan: track number of visible waste cards
    int wasteFanCount = 0;
    // Win animation timer (owned by GameWindow, but canvas exposes stop)
    void stopWinAnimation();

    signals:
    void cardMoved(int srcPile, int cardIdx, int dstPile);
    void drawRequested();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void computeLegalDestHighlights();

    friend class GameWindow;
    friend class TestGUI;
private:
    // Layout constants (logical pixels)
    static constexpr int CARD_W = 64;
    static constexpr int CARD_H = 88;
    static constexpr int STOCK_X = 12;
    static constexpr int WASTE_X = STOCK_X + CARD_W + 12; // = 88 (12 + 64 + 12)
    static constexpr int FOUND_X1 = 228, FOUND_X2 = 300, FOUND_X3 = 372, FOUND_X4 = 444;
    static constexpr int STOCK_TOP = 20, FOUND_TOP = 20;
    static constexpr int TABLEAU_X0 = 12;
    static constexpr int TABLEAU_COL_SPACING = 72;
    static constexpr int TABLEAU_TOP = 116;
    static constexpr int FACE_DOWN_OVERLAP = 12;
    static constexpr int FACE_UP_OVERLAP = 20;
    static constexpr int LOGICAL_BOARD_W = 560;
    static constexpr int LOGICAL_BOARD_H = 420;

    void computeLayout();
    void recomputeBoardHeight();
    void computeCardRects();
    // Shared waste-fan geometry: number of visible cards in the current draw
    // packet (0..3), and the on-screen rect of the top waste card. Used by
    // renderWaste, findPileAtPoint (hit) and renderDragPreview so painting,
    // hit-testing and preview always agree on the same rectangle.
    int visibleWasteCount() const;
    QRect topWasteRect() const;
    void renderLogical(QPainter& p);
    void renderStock(QPainter& p, const QRect& rect);
    void renderWaste(QPainter& p, const QRect& rect);
    void renderFoundation(QPainter& p, int idx, const QRect& rect);
    void renderTableau(QPainter& p, int idx, const QRect& rect);
    void renderDragPreview(QPainter& p, QPoint dragPhysicalPos);

    int findPileAtPoint(QPoint pos) const;
    int findCardInPile(int pileIdx, QPoint pos) const;
    void doAutoMoveToFoundation(QPoint pos);
    QPoint logicalToPhysical(QPoint logicalPos) const;
    QPoint physicalToLogical(QPoint physicalPos) const;
    bool isLegalDropTarget(int dstPile, int cardIdx, QPoint pos) const;

    // Owner (never cast QWidget parent)
    GameWindow* m_owner = nullptr;

    // Logical board
    int logicalBoardW = LOGICAL_BOARD_W;
    int logicalBoardH = LOGICAL_BOARD_H;
    double m_scale = 1.0;
    QSize m_physicalSize;

    // Logical layout rects (1x coordinates)
    QRect stockRect;
    QRect wasteRect;
    QRect foundations[4];
    QRect tableaux[7];

    // Shared cumulative card rectangles per tableau (top-first: index0=top)
    // cardRects[col][i] = logical rect of card at index i in tableau col
    struct CardRectCache {
        QVector<QVector<QRect>> rects;
        void clear() { rects.resize(7); for(auto& v : rects) v.clear(); }
        void resize(int col, int n) { if(col>=0 && col<7){if(rects[col].size()<n)rects[col].resize(n);}}
        void set(int col, int idx, const QRect& r) { if(col>=0 && col<7 && idx>=0 && idx<int(rects[col].size()))rects[col][idx]=r; }
        QRect get(int col, int idx) const { if(col>=0 && col<7 && idx>=0 && idx<int(rects[col].size()))return rects[col][idx]; return QRect(); }
        int count(int col) const { if(col>=0 && col<7)return rects[col].size(); return 0; }
    };
    CardRectCache cardRects;

    // Pile bounds (union of all card rects) for hit testing
    QRect pileBounds[7];

    // Pre-rendered logical image (1x)
    QImage m_logicalImage;
    bool m_imageDirty = true;
    int m_paintCount = 0;  // Regression test: count paintEvent calls

    GameState* gameGS = nullptr;

    // Drag state
    bool dragging = false;
    bool showDragPreview = false;
    int dragPreviewSrcPile = -1;
    int dragPreviewCardIdx = -1; // top card index (0-based from top)
    QPoint dragStartPos;
    QPoint dragCurrentPos;
};

// ============================================================
// GameWindow - Main application window
// ============================================================
class GameWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit GameWindow(QWidget* parent = nullptr);
    ~GameWindow() override = default;

    void setLanguage(const QString& locale);
    QString currentLanguage() const { return currentLang; }
    double currentScale() const { return m_scale; }
    void setCurrentScale(double scale);
    bool isGameActive() const { return gameActive; }
    bool isWinAnimationRunning() const { return m_winAnimRunning; }

    GameCanvas* canvas = nullptr;
    QScrollArea* scrollArea = nullptr;

    // WinCard struct (public for GameCanvas access)
    struct WinCard {
        Card card;
        QPoint pos;
        QPoint vel;
        QRect rect;
        bool active = false;
        int frames = 0;
        int maxFrames = 300;
    };

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

private slots:
    void newGame();
    void newGame(int drawCount);
    void undoMove();
    void drawFromStock();
    void showStats();
    int getCurrentScore() const;
    void showAbout();
    void showHelp();
    void checkWin();
    void doMove(int srcPile, int cardIdx, int dstPile);

    friend class TestGUI;
    friend class GameCanvas;
    friend class StatsDialog;

private:
    void setupUI();
    void setupMenus();
    void setupCardBackMenu();
    void setupStatusBar();
    void updateGame();
    void updateStats();
    void applyScale();
    void updateBoardGeometry();
    void notifyLayoutChanged();
    void showEvent(QShowEvent* event) override;

    // Game state
    GameState gameState;
    
    StatsManager statsManager;
    Timer gameTimer;
    GameStatusBar* statusBar_ = nullptr;
    StatsDialog* statsDialog_ = nullptr;

    QAction* actionStats = nullptr;

    int drawCountMode = 3;
    bool gameActive = false;
    QString currentLang = "en";
    QTranslator* appTranslator = nullptr;
    QAction* actionUndo = nullptr;
    QAction* actionLangEnglish = nullptr;
    QAction* actionLangSwedish = nullptr;
    QAction* actionCardBack1 = nullptr;
    QAction* actionCardBack2 = nullptr;
    QAction* actionCardBack3 = nullptr;
    QAction* actionCardBack4 = nullptr;
    
    // Card back preference
    CardBackId m_cardBackId = CardBackId::MidnightOrrery;

    // Win animation (public for GameCanvas access)
    bool m_winAnimRunning = false;
    QVector<WinCard> m_winCards;
    QTimer* m_winAnimTimer = nullptr;

    // Scaling - exact 5 values: 1.0, 1.5, 2.0, 2.5, 3.0
    double m_scale = 1.0;
    static constexpr double MIN_SCALE = 1.0;
    static constexpr double MAX_SCALE = 3.0;
    static constexpr double SCALE_STEP = 0.5;

    QSize savedWindowSize;
    QPoint savedWindowPos;
    bool m_boardResizing = false;

    // Scale helper: round to nearest 0.5 (public setter path, e.g. Ctrl+wheel
    // or the scale menu; setCurrentScale(1.25) -> 1.5 stays valid there).
    static double roundScale(double s) {
        return qRound(qBound(MIN_SCALE, s, MAX_SCALE) * 2.0) / 2.0;
    }

    // Saved-input validation — deliberately stricter than roundScale(): only
    // the five exact supported scales are accepted from settings. Anything
    // else (unsupported value such as 1.25, non-finite, malformed) normalizes
    // to exactly 1.0; valid supported values are preserved bit-exact.
    static double normalizeSavedScale(double s) {
        static constexpr double kSupportedScales[] = {1.0, 1.5, 2.0, 2.5, 3.0};
        for (double v : kSupportedScales) {
            if (qFuzzyCompare(s, v)) return v;
        }
        return 1.0;
    }

    // Stats reset confirmation
    void resetStatsConfirm();
    // Deterministic animation advance for QtTest
    void advanceWinAnimationFrame();

private slots:
    // Win animation
    void winAnimationFrame();
    void stopWinAnimation();
    void startWinAnimation();
};

// ============================================================
// GameStatusBar - Status bar with timer, score, stats
// ============================================================
class GameStatusBar : public QStatusBar {
    Q_OBJECT
public:
    explicit GameStatusBar(GameWindow* parent);
    void updateInfo(int score, int moves, int elapsed,
                    int stockCards, bool gameActive, bool won = false);
private:
    QLabel* timerLabel_ = nullptr;
    QLabel* scoreLabel_ = nullptr;
    QLabel* movesLabel_ = nullptr;
    QLabel* stockLabel_ = nullptr;
    QLabel* gameStatusLabel_ = nullptr;
};

// ============================================================
// StatsDialog - Modal dialog showing game statistics
// ============================================================
class StatsDialog : public QDialog {
    Q_OBJECT
public:
    explicit StatsDialog(StatsManager* mgr, Timer* timer, QWidget* parent = nullptr);
    void showStats(const StatsManager::Stats& s, int elapsed, int score);
    void setLanguage(const QString& lang);
    void retranslate();
    void refresh();
signals:
    void resetRequested();
private:
    void setupUI();
    QFormLayout* formLayout_ = nullptr;
    QLabel* gamesPlayedLabel_ = nullptr;
    QLabel* gamesWonLabel_ = nullptr;
    QLabel* winRateLabel_ = nullptr;
    QLabel* bestTimeLabel_ = nullptr;
    QLabel* bestScoreLabel_ = nullptr;
    QLabel* currentScoreLabel_ = nullptr;
    QLabel* currentElapsedLabel_ = nullptr;
    QPushButton* resetButton_ = nullptr;
    QPushButton* closeButton_ = nullptr;
    QString currentLang;
    StatsManager* statsMgr_ = nullptr;
    Timer* gameTimer_ = nullptr;
};
