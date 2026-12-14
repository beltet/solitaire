// Icon generator - overlapping 3-card icon with black outlines
// Original QPainter pixel art, no copyrighted resources
// Front: white Ace with red heart corners, visible blue geometric back behind
// Native 16/32 sizes, larger scaled with nearest-neighbor

#include <QApplication>
#include <QPixmap>
#include <QPainter>
#include <QFile>
#include <QString>

static void drawCard(QPainter& p, const QRect& rect, bool faceUp, bool isSelected = false) {
    p.setRenderHint(QPainter::Antialiasing, false);
    
    // Shadow
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 40));
    p.drawRoundedRect(rect.x() + 1, rect.y() + 1, rect.width() - 1, rect.height() - 1, 3, 3);
    
    // Card body
    QColor bg = faceUp ? QColor(255, 255, 255) : QColor(30, 60, 120);
    p.setBrush(bg);
    p.setPen(QPen(QColor(20, 40, 80), 1));
    p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 3, 3);
    
    if (faceUp) {
        // Red heart suit symbol - 5x4 e.g redpixels at x3,4,6,7 y7 thenx3..7y8, x4..6y9,x5y10
        int cx = rect.center().x();
        int cy = rect.center().y();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(190, 20, 20));
        p.drawRect(cx - 2, cy - 2, 2, 2);
        p.drawRect(cx + 1, cy - 2, 2, 2);
        p.drawRect(cx - 1, cy - 3, 3, 2);
        p.drawRect(cx - 2, cy, 4, 2);
        p.drawRect(cx - 1, cy + 1, 2, 1);
    } else {
        // Blue back pattern
        p.setPen(QPen(QColor(40, 80, 160), 1));
        int step = 4;
        for (int x = -rect.height(); x < rect.width(); x += step)
            p.drawLine(rect.x() + x, rect.y(), rect.x() + x + rect.height(), rect.y() + rect.height());
    }
    
    // Black outline
    p.setPen(QPen(Qt::black, 1));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(rect.x(), rect.y(), rect.width() - 1, rect.height() - 1, 3, 3);
}

static void generateIcon(const QString& path, int size) {
    int cardW = size * 2 / 3;
    int cardH = size * 3 / 4;
    int offset = size / 6;
    
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);
    
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, false);
    
    // Three overlapping cards - keep borders visible to right/top
    int x1 = (size - cardW - offset) / 2;
    int x2 = (size - cardW) / 2;
    int x3 = (size - cardW + offset) / 2;
    int y = offset / 2;
    
    drawCard(p, QRect(x1, y, cardW, cardH), false);  // back
    drawCard(p, QRect(x2, y - offset/2, cardW, cardH), false);  // middle
    drawCard(p, QRect(x3, y - offset, cardW, cardH), true);  // front
    
    p.end();
    
    pm.save(path, "PNG");
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    generateIcon(argv[1], 16);
    generateIcon(argv[2], 32);
    generateIcon(argv[3], 48);
    generateIcon(argv[4], 64);
    generateIcon(argv[5], 128);
    generateIcon(argv[6], 256);
    
    return 0;
}
