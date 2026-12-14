#include "CardPainter.h"
#include <QPixmap>
#include <QFile>
#include <QRandomGenerator>
#include <QCoreApplication>
#include <QPainter>
#include <QDebug>

// Forward declaration for procedural fallback
static void paintCardProcedural(QPainter& p, const Card& card,
                                const QRect& rect, bool isSelected);

// ============================================================
// CardPainter - UX deck-v2 PNG integration
// 52 baked 1x PNG faces + 4 PNG backs loaded via QRC at startup
// ============================================================

// Static member definitions
QVector<QImage> CardPainter::s_faceCache;
QVector<QImage> CardPainter::s_backCache;
CardBackId CardPainter::s_preferredBack = CardBackId::MidnightOrrery;
bool CardPainter::s_cacheInitialized = false;

QColor CardPainter::suitColor(Card::Suit suit) {
    switch (suit) {
        case Card::Hearts:   return QColor(190, 20, 20);
        case Card::Diamonds: return QColor(180, 50, 20);
        case Card::Clubs:    return QColor(30, 30, 50);
        case Card::Spades:   return QColor(25, 25, 35);
        default:             return Qt::black;
    }
}

void CardPainter::setPreferredBack(CardBackId id) {
    s_preferredBack = id;
}

CardBackId CardPainter::preferredBack() {
    return s_preferredBack;
}

void CardPainter::initCache() {
    if (s_cacheInitialized && !s_faceCache.isEmpty()) return;
    
    qInfo() << "CardPainter: initializing PNG cache from QRC...";
    
    // Load 52 face cards
    s_faceCache.resize(52);
    QString suits[] = {"clubs", "diamonds", "hearts", "spades"};
    QString ranks[] = {"a", "2", "3", "4", "5", "6", "7", "8", "9", "10", "j", "q", "k"};
    
    int loaded = 0;
    int failed = 0;
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 0; rank < 13; ++rank) {
            QString path = QString(":/solitaire/deck/masters/%1-%2.png")
                               .arg(suits[suit]).arg(ranks[rank]);
            QImage img(path);
            if (img.isNull() || img.size() != QSize(WIDTH, HEIGHT)) {
                qWarning() << "CardPainter: failed to load face" << path 
                           << (img.isNull() ? "(null)" : QString("(size %1x%2)").arg(img.width()).arg(img.height()));
                failed++;
            } else {
                s_faceCache[suit * 13 + rank] = img;
                loaded++;
            }
        }
    }
    
    // Load 4 back designs using full QRC URLs
    s_backCache.resize(4);
    QString backs[] = {
        ":/solitaire/deck/back-midnight-orrery.png",
        ":/solitaire/deck/back-tide-loom.png",
        ":/solitaire/deck/back-firefly-switchboard.png",
        ":/solitaire/deck/back-glasshouse-after-rain.png"
    };
    for (int i = 0; i < 4; ++i) {
        QImage img(backs[i]);
        if (img.isNull() || img.size() != QSize(WIDTH, HEIGHT)) {
            qWarning() << "CardPainter: failed to load back" << backs[i]
                       << (img.isNull() ? "(null)" : QString("(size %1x%2)").arg(img.width()).arg(img.height()));
            failed++;
        } else {
            s_backCache[i] = img;
            loaded++;
        }
    }
    
    qInfo() << "CardPainter: loaded" << loaded << "/56 images, failed" << failed;
    if (failed > 0) {
        qWarning() << "CardPainter: some assets failed to load. Procedural fallback will be used.";
    }
    
    s_cacheInitialized = true;
}

void CardPainter::clearCache() {
    s_faceCache.clear();
    s_backCache.clear();
    s_cacheInitialized = false;
    qInfo() << "CardPainter: cache cleared. Will re-init on next paint.";
}

void CardPainter::ensureCacheInternal() {
    if (!s_cacheInitialized || s_faceCache.isEmpty()) {
        initCache();
    }
}

// ---- Main card painting with PNG faces ----

void CardPainter::paintCard(QPainter& p, const Card& card,
                            const QRect& rect, bool isSelected) {
    ensureCacheInternal();
    p.setRenderHint(QPainter::Antialiasing, false);
    
    if (card.isEmpty()) return;
    
    // Load card image from cache
    int suitIdx = static_cast<int>(card.suit);
    int rankIdx = static_cast<int>(card.rank) - 1;
    int cacheIdx = suitIdx * 13 + rankIdx;
    
    if (cacheIdx < 0 || cacheIdx >= 52 || s_faceCache.isEmpty()) {
        // Fallback: procedural render
        ensureCacheInternal();
        if (s_faceCache.isEmpty()) {
            paintCardProcedural(p, card, rect, isSelected);
        }
        return;
    }
    
    const QImage& cardImg = s_faceCache[cacheIdx];
    if (cardImg.isNull()) {
        // Fallback: procedural render
        paintCardProcedural(p, card, rect, isSelected);
        return;
    }
    
    // Paint the 64x88 PNG scaled to rect using nearest neighbor (no smooth)
    p.drawImage(rect, cardImg, cardImg.rect());
    
    // Selected highlight: subtle blue tint border without blur
    if (isSelected) {
        p.setPen(QPen(QColor(100, 180, 255), 2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);
    }
}

// ---- Procedural fallback (kept for tests/edge cases) ----

// ---- Procedural fallback (kept for tests/edge cases) ----
static void paintCardProcedural(QPainter& p, const Card& card,
                                const QRect& rect, bool isSelected) {
    p.setRenderHint(QPainter::Antialiasing, false);
    QColor bg = isSelected ? QColor(240, 245, 255) : CardPainter::CARD_BG;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 40));
    p.drawRoundedRect(rect.x() + 2, rect.y() + 2, rect.width() - 2, rect.height() - 2, 4, 4);

    p.setBrush(bg);
    p.setPen(QPen(CardPainter::CARD_BORDER, 1));
    p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);

    // Corner marks
    QColor col = CardPainter::suitColor(card.suit);
    QString rankStr = card.rankString();
    QRect cornerTL(rect.x() + CardPainter::CORNER_MARGIN, rect.y() + CardPainter::CORNER_MARGIN,
                   CardPainter::CORNER_SIZE, CardPainter::CORNER_SIZE);
    if (rankStr == "J" || rankStr == "Q" || rankStr == "K") {
        // Simplified rank glyph for procedural fallback
        p.setFont(QFont("Arial", CardPainter::CORNER_FONT_SIZE, QFont::Bold));
        p.setPen(col);
        p.drawText(cornerTL, Qt::AlignLeft | Qt::AlignTop, rankStr);
    } else {
        p.setFont(QFont("Arial", CardPainter::CORNER_FONT_SIZE, QFont::Bold));
        p.setPen(col);
        p.drawText(cornerTL, Qt::AlignLeft | Qt::AlignTop, rankStr);
    }

    QRect suitTL(rect.x() + CardPainter::CORNER_MARGIN, rect.y() + CardPainter::CORNER_MARGIN + 9,
                 CardPainter::CORNER_SIZE, CardPainter::CORNER_SIZE);
    p.setPen(col);
    p.setFont(QFont("Arial", 9, QFont::Bold));
    p.drawText(suitTL, Qt::AlignLeft | Qt::AlignTop, card.suitSymbol());

    // Center content (simplified)
    int centerW = rect.width() - 16;
    int centerH = rect.height() - 24;
    QRect centerRect(rect.x() + 8, rect.y() + 14, centerW, centerH);

    if (card.rank == Card::Ace) {
        CardPainter::paintSmallSuit(p, centerRect, card.suit);
    } else if (card.rank >= Card::Two && card.rank <= Card::Ten) {
        CardPainter::paintPips(p, centerRect, card.rank, card.suit);
    } else if (card.rank == Card::Jack || card.rank == Card::Queen || card.rank == Card::King) {
        CardPainter::paintCourtCard(p, centerRect, card.suit, card.rank);
    }

    if (isSelected) {
        p.setPen(QPen(QColor(100, 180, 255), 2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);
    }
}

void CardPainter::paintCardBack(QPainter& p, const QRect& rect, bool isSelected) {
    ensureCacheInternal();
    p.setRenderHint(QPainter::Antialiasing, false);
    
    // Load back image from cache
    int backIdx = static_cast<int>(s_preferredBack);
    if (backIdx < 0 || backIdx >= 4 || s_backCache.isEmpty()) {
        backIdx = 0;
    }
    
    const QImage& backImg = s_backCache[backIdx];
    if (backImg.isNull() || backImg.size() != QSize(WIDTH, HEIGHT)) {
        // Fallback: procedural back
        QColor backColor = QColor(30, 60, 120);
        p.setBrush(backColor);
        p.setPen(QPen(QColor(20, 40, 80), 1));
        p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);
        return;
    }
    
    // Paint the 64x88 back PNG scaled to rect using nearest neighbor
    p.drawImage(rect, backImg, backImg.rect());
    
    if (isSelected) {
        p.setPen(QPen(QColor(100, 180, 255), 2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);
    }
}

void CardPainter::paintStockCard(QPainter& p, const QRect& rect) {
    paintCardBack(p, rect);
}

void CardPainter::paintTable(QPainter& p, const QRect& rect) {
    p.setRenderHint(QPainter::Antialiasing, false);
    p.fillRect(rect, TABLE_COLOR);
    p.setPen(QPen(QColor(0, 80, 0), 0.5));
    for (int y = rect.y(); y < rect.bottom(); y += 4)
        p.drawLine(rect.left(), y, rect.right(), y);
    p.setPen(QPen(QColor(60, 140, 60), 3));
    p.drawLine(rect.topLeft(), rect.topRight());
    p.drawLine(rect.topLeft(), rect.bottomLeft());
    p.setPen(QPen(QColor(0, 40, 0), 3));
    p.drawLine(rect.bottomLeft(), rect.bottomRight());
    p.drawLine(rect.topRight(), rect.bottomRight());
}

void CardPainter::paintFoundationSlot(QPainter& p, const QRect& rect) {
    p.setPen(QPen(QColor(100, 150, 100), 1, Qt::DashLine));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(rect.x() + 2, rect.y() + 2, rect.width() - 4, rect.height() - 4, 4, 4);
    p.setPen(QPen(QColor(80, 120, 80), 1));
    p.setFont(QFont("Arial", 20, QFont::Light));
    p.setBrush(QColor(60, 100, 60));
    p.drawText(rect, Qt::AlignCenter, "\u2660");
}

void CardPainter::paintTableauColumn(QPainter& p, const QRect& rect, int colNum) {
    p.setPen(QPen(QColor(80, 120, 80), 1));
    p.setFont(QFont("Arial", 9, QFont::Bold));
    p.drawText(rect, Qt::AlignCenter, QString::number(colNum));
}

// ---- Procedural pip/court helpers (kept for foundation slots, tests) ----

static void paintHeartPip(QPainter& p, const QPoint& c) {
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(190, 20, 20));
    p.drawRect(c.x() - 3, c.y() - 3, 3, 3);
    p.drawRect(c.x() + 1, c.y() - 3, 3, 3);
    p.drawRect(c.x() - 1, c.y() - 4, 3, 2);
    p.drawRect(c.x() - 3, c.y(), 7, 3);
    p.drawRect(c.x() - 2, c.y() + 2, 5, 2);
    p.drawRect(c.x() - 1, c.y() + 4, 3, 1);
    p.drawRect(c.x(), c.y() + 5, 1, 1);
}

static void paintDiamondPip(QPainter& p, const QPoint& c) {
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(180, 50, 20));
    p.drawRect(c.x(), c.y() - 4, 1, 1);
    p.drawRect(c.x() - 1, c.y() - 3, 3, 1);
    p.drawRect(c.x() - 2, c.y() - 2, 5, 1);
    p.drawRect(c.x() - 3, c.y() - 1, 7, 1);
    p.drawRect(c.x() - 3, c.y(), 7, 1);
    p.drawRect(c.x() - 3, c.y() + 1, 7, 1);
    p.drawRect(c.x() - 2, c.y() + 2, 5, 1);
    p.drawRect(c.x() - 1, c.y() + 3, 3, 1);
    p.drawRect(c.x(), c.y() + 4, 1, 1);
}

static void paintClubPip(QPainter& p, const QPoint& c) {
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(30, 30, 50));
    p.drawRect(c.x() - 2, c.y() - 3, 5, 3);
    p.drawRect(c.x() - 3, c.y() - 2, 7, 2);
    p.drawRect(c.x() - 4, c.y() - 1, 3, 2);
    p.drawRect(c.x() + 2, c.y() - 1, 3, 2);
    p.drawRect(c.x() - 1, c.y() + 1, 3, 2);
    p.drawRect(c.x() - 1, c.y() + 3, 2, 3);
    p.drawRect(c.x(), c.y() + 5, 1, 1);
}

static void paintSpadePip(QPainter& p, const QPoint& c) {
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(25, 25, 35));
    p.drawRect(c.x() - 1, c.y() + 3, 2, 3);
    p.drawRect(c.x(), c.y() + 5, 1, 1);
    p.drawRect(c.x() - 3, c.y() + 2, 7, 2);
    p.drawRect(c.x() - 2, c.y(), 5, 3);
    p.drawRect(c.x() - 1, c.y() - 2, 3, 3);
    p.drawRect(c.x(), c.y() - 4, 1, 2);
}

void CardPainter::paintSmallSuit(QPainter& p, const QRect& rect, Card::Suit suit) {
    p.setPen(Qt::NoPen);
    QColor col = suitColor(suit);
    p.setBrush(col);
    int cx = rect.center().x();
    int cy = rect.center().y();
    switch (suit) {
        case Card::Hearts:   paintHeartPip(p, QPoint(cx, cy)); break;
        case Card::Diamonds: paintDiamondPip(p, QPoint(cx, cy)); break;
        case Card::Clubs:    paintClubPip(p, QPoint(cx, cy)); break;
        case Card::Spades:   paintSpadePip(p, QPoint(cx, cy)); break;
        default: break;
    }
}

void CardPainter::paintPip(QPainter& p, const QPoint& center, Card::Suit suit, bool isRed) {
    QColor col = isRed ? QColor(190, 20, 20) : QColor(30, 30, 40);
    p.setPen(Qt::NoPen);
    p.setBrush(col);
    switch (suit) {
        case Card::Hearts:   paintHeartPip(p, center); break;
        case Card::Diamonds: paintDiamondPip(p, center); break;
        case Card::Clubs:    paintClubPip(p, center); break;
        case Card::Spades:   paintSpadePip(p, center); break;
        default: break;
    }
}

void CardPainter::paintPips(QPainter& p, const QRect& cardRect,
                            Card::Rank rank, Card::Suit suit) {
    if (rank <= 1 || rank > 10) return;
    bool isRed = (suit == Card::Hearts || suit == Card::Diamonds);
    int cx = cardRect.center().x();
    int cy = cardRect.center().y();
    
    switch (rank) {
        case 2:
            paintPip(p, QPoint(cx, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx, cy + 18), suit, isRed);
            break;
        case 3:
            paintPip(p, QPoint(cx, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx, cy), suit, isRed);
            paintPip(p, QPoint(cx, cy + 20), suit, isRed);
            break;
        case 4:
            paintPip(p, QPoint(cx - 12, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 14), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 14), suit, isRed);
            break;
        case 5:
            paintPip(p, QPoint(cx - 12, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx, cy), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 14), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 14), suit, isRed);
            break;
        case 6:
            paintPip(p, QPoint(cx - 12, cy - 16), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 16), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 16), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 16), suit, isRed);
            break;
        case 7:
            paintPip(p, QPoint(cx - 12, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy), suit, isRed);
            paintPip(p, QPoint(cx, cy - 10), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 20), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 20), suit, isRed);
            break;
        case 8:
            paintPip(p, QPoint(cx - 12, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy - 6), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 6), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 6), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 6), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 18), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 18), suit, isRed);
            break;
        case 9:
            paintPip(p, QPoint(cx - 12, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy - 8), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 8), suit, isRed);
            paintPip(p, QPoint(cx, cy), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 8), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 8), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 20), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 20), suit, isRed);
            break;
        case 10:
            paintPip(p, QPoint(cx - 12, cy - 24), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 24), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy - 12), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy - 12), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 12), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 12), suit, isRed);
            paintPip(p, QPoint(cx - 12, cy + 24), suit, isRed);
            paintPip(p, QPoint(cx + 12, cy + 24), suit, isRed);
            break;
        default: return;
    }
}

static QColor courtSuitColor(Card::Suit suit) {
    switch (suit) {
        case Card::Hearts:   return QColor(190, 20, 20);
        case Card::Diamonds: return QColor(180, 50, 20);
        case Card::Clubs:    return QColor(30, 30, 50);
        case Card::Spades:   return QColor(25, 25, 35);
        default:             return Qt::black;
    }
}

static void paintCourtFigure(QPainter& p, const QRect& rect, Card::Suit suit, Card::Rank rank) {
    QColor col = courtSuitColor(suit);
    p.setRenderHint(QPainter::Antialiasing, false);
    p.setPen(col);
    p.setBrush(Qt::NoBrush);

    int cx = rect.center().x();
    int cy = rect.center().y();
    int w = rect.width();
    int h = rect.height();

    p.drawRect(rect.x() + 2, rect.y() + 2, w - 4, h - 4);
    p.drawRect(rect.x() + 4, rect.y() + 4, w - 8, h - 8);

    if (rank == Card::King) {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 5, cy - 16, 10, 3);
        p.drawRect(cx - 4, cy - 20, 2, 4);
        p.drawRect(cx, cy - 22, 2, 6);
        p.drawRect(cx + 3, cy - 20, 2, 4);
        p.setBrush(col);
        p.drawRect(cx - 4, cy - 20, 2, 2);
        p.drawRect(cx + 3, cy - 20, 2, 2);
    } else if (rank == Card::Queen) {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 6, cy - 15, 12, 2);
        p.drawRect(cx - 3, cy - 18, 2, 3);
        p.drawRect(cx, cy - 19, 2, 4);
        p.drawRect(cx + 2, cy - 18, 2, 3);
        p.setBrush(col);
        p.drawRect(cx - 1, cy - 16, 3, 2);
    } else {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 4, cy - 15, 8, 2);
        p.drawRect(cx - 2, cy - 18, 5, 3);
    }

    p.setPen(col); p.setBrush(Qt::NoBrush);
    p.drawRect(cx - 2, cy - 11, 5, 5);
    p.setBrush(col);
    p.drawRect(cx - 1, cy - 9, 2, 2);
    if (rank == Card::King) {
        p.drawRect(cx - 2, cy - 6, 6, 3);
    } else if (rank == Card::Queen) {
        p.drawRect(cx - 3, cy - 9, 2, 5);
        p.drawRect(cx + 2, cy - 9, 2, 5);
    } else {
        p.drawRect(cx - 2, cy - 9, 6, 2);
    }

    p.setPen(col); p.setBrush(Qt::NoBrush);
    p.drawRect(cx - 3, cy - 4, 7, 6);
    p.drawRect(cx - 5, cy - 4, 2, 2);
    p.drawRect(cx + 4, cy - 4, 2, 2);
    p.drawRect(cx - 1, cy - 2, 4, 2);

    if (rank == Card::King) {
        p.drawRect(cx - 7, cy - 3, 3, 2);
        p.drawRect(cx + 5, cy - 3, 3, 2);
        p.drawRect(cx + 7, cy - 12, 2, 10);
        p.drawRect(cx + 6, cy - 13, 4, 2);
    } else if (rank == Card::Queen) {
        p.drawRect(cx - 6, cy - 2, 3, 2);
        p.drawRect(cx + 4, cy - 2, 3, 2);
        p.drawRect(cx - 7, cy - 14, 2, 12);
        p.drawRect(cx - 8, cy - 16, 4, 3);
    } else {
        p.drawRect(cx - 5, cy - 1, 3, 2);
        p.drawRect(cx + 3, cy - 1, 3, 2);
        p.drawLine(cx + 5, cy, cx + 8, cy - 14);
    }

    p.drawRect(cx - 2, cy + 3, 3, 5);
    p.drawRect(cx + 1, cy + 3, 3, 5);
    p.drawRect(cx - 3, cy + 7, 4, 2);
    p.drawRect(cx + 1, cy + 7, 4, 2);

    // Bottom half
    if (rank == Card::King) {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 5, cy + 13, 10, 3);
        p.drawRect(cx - 4, cy + 17, 2, 4);
        p.drawRect(cx, cy + 17, 2, 6);
        p.drawRect(cx + 3, cy + 17, 2, 4);
        p.setBrush(col);
        p.drawRect(cx - 4, cy + 17, 2, 2);
        p.drawRect(cx + 3, cy + 17, 2, 2);
    } else if (rank == Card::Queen) {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 6, cy + 13, 12, 2);
        p.drawRect(cx - 3, cy + 16, 2, 3);
        p.drawRect(cx, cy + 16, 2, 4);
        p.drawRect(cx + 2, cy + 16, 2, 3);
        p.setBrush(col);
        p.drawRect(cx - 1, cy + 14, 3, 2);
    } else {
        p.setPen(col); p.setBrush(Qt::NoBrush);
        p.drawRect(cx - 4, cy + 13, 8, 2);
        p.drawRect(cx - 2, cy + 16, 5, 3);
    }

    p.setPen(col); p.setBrush(Qt::NoBrush);
    p.drawRect(cx - 2, cy + 6, 5, 5);
    p.setBrush(col);
    p.drawRect(cx - 1, cy + 8, 2, 2);
    if (rank == Card::King) {
        p.drawRect(cx - 2, cy + 9, 6, 3);
    } else if (rank == Card::Queen) {
        p.drawRect(cx - 3, cy + 6, 2, 5);
        p.drawRect(cx + 2, cy + 6, 2, 5);
    } else {
        p.drawRect(cx - 2, cy + 6, 6, 2);
    }

    p.setPen(col); p.setBrush(Qt::NoBrush);
    p.drawRect(cx - 3, cy + 11, 7, 6);
    p.drawRect(cx - 5, cy + 11, 2, 2);
    p.drawRect(cx + 4, cy + 11, 2, 2);
    p.drawRect(cx - 1, cy + 13, 4, 2);

    if (rank == Card::King) {
        p.drawRect(cx - 7, cy + 12, 3, 2);
        p.drawRect(cx + 5, cy + 12, 3, 2);
        p.drawRect(cx + 7, cy + 1, 2, 10);
        p.drawRect(cx + 6, cy, 4, 2);
    } else if (rank == Card::Queen) {
        p.drawRect(cx - 6, cy + 13, 3, 2);
        p.drawRect(cx + 4, cy + 13, 3, 2);
        p.drawRect(cx - 7, cy + 2, 2, 12);
        p.drawRect(cx - 8, cy, 4, 3);
    } else {
        p.drawRect(cx - 5, cy + 14, 3, 2);
        p.drawRect(cx + 3, cy + 14, 3, 2);
        p.drawLine(cx + 5, cy + 15, cx + 8, cy + 1);
    }

    p.drawRect(cx - 2, cy + 17, 3, 5);
    p.drawRect(cx + 1, cy + 17, 3, 5);
    p.drawRect(cx - 3, cy + 21, 4, 2);
    p.drawRect(cx + 1, cy + 21, 4, 2);
}

void CardPainter::paintCourtCard(QPainter& p, const QRect& rect, Card::Suit suit, Card::Rank rank) {
    paintCourtFigure(p, rect, suit, rank);
}
