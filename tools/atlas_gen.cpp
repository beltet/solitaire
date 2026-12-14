// Art atlas generator - renders all 52 cards + back at 1x and 3x
// Project-local deterministic rendering, no copyrighted resources
// Supports independent image visual review

#include <QApplication>
#include <QPixmap>
#include <QPainter>
#include <QFile>
#include <QString>
#include <QVector>
#include "../src/engine/GameEngine.h"
#include "../src/gui/CardPainter.h"

static void renderAtlas(const QString& path, int scale) {
    const int CARD_W = CardPainter::WIDTH;
    const int CARD_H = CardPainter::HEIGHT;
    const int COLS = 14;
    const int ROWS = 8;  // 4 suits * 13 ranks + 1 back + padding
    
    QPixmap atlas(COLS * CARD_W * scale, ROWS * CARD_H * scale);
    atlas.fill(Qt::transparent);
    
    QPainter p(&atlas);
    p.setRenderHint(QPainter::Antialiasing, false);
    p.scale(scale, scale);
    
    // Render cards
    int idx = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 1; rank <= 13; rank++) {
            int col = idx % COLS;
            int row = idx / COLS;
            QRect rect(col * CARD_W, row * CARD_H, CARD_W, CARD_H);
            
            Card card(static_cast<Card::Suit>(suit), static_cast<Card::Rank>(rank));
            CardPainter::paintCard(p, card, rect);
            idx++;
        }
    }
    
    // Render back
    QRect backRect((idx % COLS) * CARD_W, (idx / COLS) * CARD_H, CARD_W, CARD_H);
    CardPainter::paintCardBack(p, backRect);
    
    p.end();
    atlas.save(path, "PNG");
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // Initialize PNG cache before rendering
    CardPainter::initCache();
    
    if (argc < 3) {
        qCritical() << "Usage: atlas_gen <path_1x> <path_3x>";
        return 1;
    }
    
    renderAtlas(argv[1], 1);  // 1x atlas
    renderAtlas(argv[2], 3);  // 3x atlas
    
    return 0;
}
