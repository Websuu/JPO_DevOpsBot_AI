#include <QApplication>
#include "MainWindow.h"
#include "Logger.h"

/// @brief Main entry point for the DevOpsBot AI application.
int main(int argc, char *argv[]) {
    Logger::info("Starting DevOpsBot AI application...");
    QApplication app(argc, argv);

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
