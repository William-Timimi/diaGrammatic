#include "MainWindow.h"
#include "widgets/FontSelector.h"
#include <QApplication>
#include <QTimer>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("UML Prompt Generator");
    app.setOrganizationName("UML Tools");
    app.setApplicationVersion("1.0");

    MainWindow window;
    window.show();

    // Warm the font catalogue right after startup (deferred so the window paints
    // first) so the Style Guide font drop-down opens instantly the first time.
    QTimer::singleShot(0, &app, [] { FontSelector::preload(); });

    return app.exec();
}
