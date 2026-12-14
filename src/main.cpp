#include <QApplication>
#include <QStyleFactory>
#include <QFont>
#include <QIcon>
#include "GameWindow.h"
#include "CardPainter.h"

// Generate a card-shaped icon at runtime from embedded source
static QIcon generateIcon() {
    // Use embedded PNG resources if available
    QIcon icon;
    icon.addFile(":/solitaire/icons/icon_16.png");
    icon.addFile(":/solitaire/icons/icon_32.png");
    icon.addFile(":/solitaire/icons/icon_48.png");
    icon.addFile(":/solitaire/icons/icon_64.png");
    icon.addFile(":/solitaire/icons/icon_128.png");
    icon.addFile(":/solitaire/icons/icon_256.png");
    
    // Fallback: if resources not loaded, generate programmatically
    if (icon.isNull()) {
        QPixmap pix(256, 256);
        pix.fill(Qt::transparent);
        QPainter p(&pix);
        p.setRenderHint(QPainter::Antialiasing, false);
        
        int cx = 128, cy = 128;
        int w = 100, h = 140;
        int x = cx - w/2, y = cy - h/2;
        
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 30));
        p.drawRoundedRect(x + 4, y + 4, w - 2, h - 2, 6, 6);
        
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(180, 180, 180), 1));
        p.drawRoundedRect(x, y, w - 1, h - 1, 6, 6);
        
        p.setPen(Qt::black);
        p.setBrush(Qt::black);
        p.drawEllipse(cx - 10, cy - 12, 20, 20);
        p.drawRect(cx - 3, cy + 5, 6, 8);
        
        p.end();
        icon = QIcon(pix);
    }
    
    return icon;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Solitaire");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Solitaire");
    app.setOrganizationDomain("solitaire.example");

    QFont font("Arial", 10);
    app.setFont(font);
    app.setStyle(QStyleFactory::create("Fusion"));

    // Initialize card art cache (loads 52 faces + 4 backs from QRC)
    CardPainter::initCache();

    app.setWindowIcon(generateIcon());

    GameWindow window;
    window.show();

    return app.exec();
}
