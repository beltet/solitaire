// ---- Corner rank glyph (integer rects, readable) ----
// Properly sets pen/brush color, no uninitialized brush fill over glyph holes
// Bounding boxes corner region e.g x3..12,y3..18 mirrored with suit correctly red/black

static void paintRankGlyph(QPainter& p, const QRect& rect, char rankChar, QColor color) {
    int x = rect.x();
    int y = rect.y();
    int w = rect.width();
    int h = rect.height();
    p.setPen(Qt::NoPen);
    p.setBrush(color);  // Explicit color, not from pen state

    int grid[7][5];
    memset(grid, 0, sizeof(grid));

    switch (rankChar) {
        case 'A':
            grid[0][2] = 1;
            grid[1][1] = 1; grid[1][3] = 1;
            grid[2][0] = 1; grid[2][1] = 1; grid[2][2] = 1; grid[2][3] = 1; grid[2][4] = 1;
            grid[3][1] = 1; grid[3][3] = 1;
            grid[4][1] = 1; grid[4][3] = 1;
            grid[5][1] = 1; grid[5][3] = 1;
            grid[6][0] = 1; grid[6][1] = 1; grid[6][2] = 1; grid[6][3] = 1; grid[6][4] = 1;
            break;
        case 'K':
            grid[0][0] = 1; grid[0][2] = 1;
            grid[1][0] = 1; grid[1][3] = 1;
            grid[2][0] = 1; grid[2][1] = 1; grid[2][2] = 1; grid[2][3] = 1;
            grid[3][0] = 1; grid[3][2] = 1; grid[3][4] = 1;
            grid[4][0] = 1; grid[4][2] = 1;
            grid[5][0] = 1; grid[5][3] = 1;
            grid[6][0] = 1; grid[6][2] = 1;
            break;
        case 'Q':
            grid[0][1] = 1; grid[0][2] = 1; grid[0][3] = 1;
            grid[1][0] = 1; grid[1][1] = 1; grid[1][2] = 1; grid[1][3] = 1; grid[1][4] = 1;
            grid[2][0] = 1; grid[2][1] = 1; grid[2][2] = 1; grid[2][3] = 1; grid[2][4] = 1;
            grid[3][0] = 1; grid[3][1] = 1; grid[3][2] = 1; grid[3][3] = 1; grid[3][4] = 1;
            grid[4][0] = 1; grid[4][2] = 1; grid[4][4] = 1;
            grid[5][1] = 1; grid[5][3] = 1;
            grid[6][2] = 1;
            break;
        case 'J':
            grid[0][1] = 1; grid[0][2] = 1; grid[0][3] = 1;
            grid[1][2] = 1;
            grid[2][2] = 1;
            grid[3][2] = 1;
            grid[4][2] = 1;
            grid[5][1] = 1; grid[5][2] = 1;
            grid[6][0] = 1; grid[6][1] = 1;
            break;
        default:
            break;
    }

    int cellW = w / 5;
    int cellH = h / 7;
    for (int row = 0; row < 7; row++)
        for (int col = 0; col < 5; col++)
            if (grid[row][col])
                p.drawRect(x + col * cellW, y + row * cellH, cellW, cellH);
}

// ---- Main card painting ----

void CardPainter::paintCard(QPainter& p, const Card& card,
                            const QRect& rect, bool isSelected) {
    p.setRenderHint(QPainter::Antialiasing, false);
    QColor bg = isSelected ? QColor(240, 245, 255) : CARD_BG;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 40));
    p.drawRoundedRect(rect.x() + 2, rect.y() + 2, rect.width() - 2, rect.height() - 2, 4, 4);

    p.setBrush(bg);
    p.setPen(QPen(CARD_BORDER, 1));
    p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);

    // Corner marks (top-left) - suit color preserved
    QColor col = suitColor(card.suit);
    
    QString rankStr = card.rankString();
    QRect cornerTL(rect.x() + CORNER_MARGIN, rect.y() + CORNER_MARGIN,
                   CORNER_SIZE, CORNER_SIZE);
    if (rankStr == "J" || rankStr == "Q" || rankStr == "K") {
        paintRankGlyph(p, cornerTL, rankStr[0].toLatin1(), col);
    } else {
        p.setFont(QFont("Arial", CORNER_FONT_SIZE, QFont::Bold));
        p.setPen(col);
        p.drawText(cornerTL, Qt::AlignLeft | Qt::AlignTop, rankStr);
    }

    QRect suitTL(rect.x() + CORNER_MARGIN, rect.y() + CORNER_MARGIN + 9,
                 CORNER_SIZE, CORNER_SIZE);
    p.setPen(col);
    p.setFont(QFont("Arial", 9, QFont::Bold));
    p.drawText(suitTL, Qt::AlignLeft | Qt::AlignTop, card.suitSymbol());

    // Corner marks (bottom-right, rotated)
    QRect cornerBR(rect.right() - CORNER_SIZE - CORNER_MARGIN,
                   rect.bottom() - CORNER_SIZE * 2 - CORNER_MARGIN,
                   CORNER_SIZE, CORNER_SIZE);
    p.save();
    p.translate(cornerBR.right(), cornerBR.bottom());
    p.rotate(180);
    if (rankStr == "J" || rankStr == "Q" || rankStr == "K") {
        paintRankGlyph(p, QRect(0, 0, CORNER_SIZE, CORNER_SIZE), rankStr[0].toLatin1(), col);
    } else {
        p.setFont(QFont("Arial", CORNER_FONT_SIZE, QFont::Bold));
        p.setPen(col);
        p.drawText(0, 0, CORNER_SIZE, CORNER_SIZE, Qt::AlignLeft | Qt::AlignTop, rankStr);
    }
    QRect suitBR(0, 9, CORNER_SIZE, CORNER_SIZE);
    p.drawText(suitBR, Qt::AlignLeft | Qt::AlignTop, card.suitSymbol());
    p.restore();

    // Center content
    int centerW = rect.width() - 16;
    int centerH = rect.height() - 24;
    QRect centerRect(rect.x() + 8, rect.y() + 14, centerW, centerH);

    if (card.rank == Card::Jack || card.rank == Card::Queen || card.rank == Card::King) {
        paintCourtCard(p, centerRect, card.suit, card.rank);
    } else if (card.rank >= Card::Two && card.rank <= Card::Ten) {
        paintPips(p, centerRect, card.rank, card.suit);
    } else if (card.rank == Card::Ace) {
        paintSmallSuit(p, centerRect, card.suit);
    }

    if (isSelected) {
        p.setPen(QPen(QColor(100, 180, 255), 2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);
    }
}

void CardPainter::paintCardBack(QPainter& p, const QRect& rect, bool isSelected) {
    p.setRenderHint(QPainter::Antialiasing, false);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 40));
    p.drawRoundedRect(rect.x() + 2, rect.y() + 2, rect.width() - 2, rect.height() - 2, 4, 4);

    QColor backColor = QColor(30, 60, 120);
    p.setBrush(backColor);
    p.setPen(QPen(QColor(20, 40, 80), 1));
    p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 4, 4);

    p.save();
    p.setClipRect(rect.adjusted(1, 1, -1, -1));
    p.setPen(QPen(QColor(40, 80, 160), 1));
    int step = 6;
    for (int x = -rect.height(); x < rect.width(); x += step)
        p.drawLine(rect.x() + x, rect.y(), rect.x() + x + rect.height(), rect.y() + rect.height());
    p.restore();

    p.setPen(QPen(QColor(50, 100, 180), 1));
    p.drawRect(rect.x() + 3, rect.y() + 3, rect.width() - 7, rect.height() - 7);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(50, 100, 180));
    QRect emblem(rect.center().x() - 8, rect.center().y() - 10, 16, 20);
    p.drawEllipse(emblem);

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
