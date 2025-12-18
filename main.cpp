/**
 * @file main.cpp
 * @brief Entry point for the application.
 *
 * Initializes the QApplication and shows the main window.
 */

#include "mainwindow.h"
#include <QApplication>

/**
 * @brief Main function.
 *
 * Creates the QApplication object and shows the main window.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return Application exit status.
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
