#include "CardPainter.h"
#include <cstring>

// ============================================================
// CardPainter - Original QPainter pixel art rendering
// No copyrighted resources, no network access
// All graphics are procedurally generated with QPainter
// ============================================================

QColor CardPainter::suitColor(Card::Suit suit) {
    switch (suit) {
        case Card::Hearts:   return QColor(190, 20, 20);
        case Card::Diamonds: return QColor(180, 50, 20);
        case Card::Clubs:    return QColor(30, 30, 50);
        case Card::Spades:   return QColor(25, 25, 35);
        default:             return Qt::black;
    }
}

// ---- Traditional pip shapes (integer rects, no antialias) ----
// Reduced to 7x9 footprint for non-overlapping layout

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

// ---- Pip layout grid: 2 columns x 5 rows inside x18..46 y18..70 ----
// >=2px gap between pips, conventional layouts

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
            paintPip(p, QPoint(cx - 8, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 14), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 14), suit, isRed);
            break;
        case 5:
            paintPip(p, QPoint(cx - 8, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 14), suit, isRed);
            paintPip(p, QPoint(cx, cy), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 14), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 14), suit, isRed);
            break;
        case 6:
            paintPip(p, QPoint(cx - 8, cy - 16), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 16), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 16), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 16), suit, isRed);
            break;
        case 7:
            paintPip(p, QPoint(cx - 8, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx, cy - 4), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 10), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 10), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 18), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 18), suit, isRed);
            break;
        case 8:
            paintPip(p, QPoint(cx - 8, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 18), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy - 6), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 6), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 6), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 6), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 18), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 18), suit, isRed);
            break;
        case 9:
            paintPip(p, QPoint(cx - 8, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy - 8), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 8), suit, isRed);
            paintPip(p, QPoint(cx, cy), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 8), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 8), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 20), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 20), suit, isRed);
            break;
        case 10:
            paintPip(p, QPoint(cx - 8, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 20), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy - 10), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 10), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy - 2), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy - 2), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 10), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 10), suit, isRed);
            paintPip(p, QPoint(cx - 8, cy + 20), suit, isRed);
            paintPip(p, QPoint(cx + 8, cy + 20), suit, isRed);
            break;
        default: return;
    }
}
