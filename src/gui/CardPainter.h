#pragma once

#include <QPainter>
#include <QRect>
#include <QFont>
#include <QColor>
#include <QBrush>
#include <QPen>
#include <QImage>
#include <QVector>
#include <QSettings>

#include "../engine/GameEngine.h"

// Card back design IDs (stable enum for preferences)
enum class CardBackId : int {
    MidnightOrrery = 0,
    TideLoom = 1,
    FireflySwitchboard = 2,
    GlasshouseAfterRain = 3,
    Count = 4
};

// ============================================================
// CardPainter - Static utility for rendering cards with QPainter
// UX deck-v2: 52 baked 1x PNG faces + 4 PNG backs via QRC
// Integer logical coordinates, no smooth/anti-alias, NN at 1.5/2/2.5/3
// All assets cached once in memory, no file I/O per frame
// ============================================================
class CardPainter {
public:
    static constexpr int WIDTH = 64;
    static constexpr int HEIGHT = 88;
    static constexpr int CORNER_SIZE = 16;
    static constexpr int CORNER_MARGIN = 3;
    static constexpr int CORNER_FONT_SIZE = 10;
    static constexpr int PIP_SIZE = 8;
    static constexpr int COURT_ICON_SIZE = 16;
    static constexpr QColor CARD_BG = QColor(255, 255, 255);
    static constexpr QColor CARD_BORDER = QColor(180, 180, 180);
    static constexpr QColor TABLE_COLOR = QColor(0, 100, 0);
    static constexpr QColor TABLE_LIGHT = QColor(34, 120, 34);
    static constexpr QColor TABLE_SHADOW = QColor(0, 60, 0);

    // Card back ID setter (called from GameWindow constructor)
    static void setPreferredBack(CardBackId id);
    static CardBackId preferredBack();

    // Initialize cached images from QRC (called once at startup)
    static void initCache();
    static void clearCache();
    
    // Internal: ensure cache is initialized (used by paint functions)
    static void ensureCacheInternal();

    static void paintCard(QPainter& p, const Card& card,
                          const QRect& rect, bool isSelected = false);
    static void paintCardBack(QPainter& p, const QRect& rect,
                              bool isSelected = false);
    static void paintStockCard(QPainter& p, const QRect& rect);
    static void paintTable(QPainter& p, const QRect& rect);
    static void paintFoundationSlot(QPainter& p, const QRect& rect);
    static void paintTableauColumn(QPainter& p, const QRect& rect, int colNum);
    static QColor suitColor(Card::Suit suit);
    static void paintSmallSuit(QPainter& p, const QRect& rect, Card::Suit suit);
    static void paintCourtCard(QPainter& p, const QRect& rect, Card::Suit suit, Card::Rank rank = Card::Jack);
    static void paintPip(QPainter& p, const QPoint& center, Card::Suit suit,
                         bool isRed);
    static void paintPips(QPainter& p, const QRect& cardRect,
                         Card::Rank rank, Card::Suit suit);

private:
    // Load a single face card PNG from QRC into cache
    static QImage loadFaceCard(const QString& path);
    // Load a back design PNG from QRC into cache
    static QImage loadBackCard(const QString& path);
    
    // Cached images
    static QVector<QImage> s_faceCache;  // 52 images, index = suit*13 + (rank-1)
    static QVector<QImage> s_backCache;  // 4 images
    static CardBackId s_preferredBack;
    static bool s_cacheInitialized;
};
