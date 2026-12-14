// ---- Court card: ornate mirrored human-style figure ----
// Two halves rotated 180°, distinct J/Q/K attributes, limited palette
// Central court frame strictly interior x14..50 y18..70 avoids indices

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

    // Ornamental border - strictly interior avoids indices
    p.drawRect(rect.x() + 2, rect.y() + 2, w - 4, h - 4);
    p.drawRect(rect.x() + 4, rect.y() + 4, w - 8, h - 8);

    // ---- TOP HALF (upright) ----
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

    // ---- BOTTOM HALF (mirrored 180°) ----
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
