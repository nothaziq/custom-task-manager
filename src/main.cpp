#include <QApplication>

#include "MainWindow.h"

namespace {

const char *kStyleSheet = R"(
QMainWindow, QWidget {
    background-color: #1e1f2b;
    color: #e6e6ef;
    font-size: 13px;
}
QLineEdit {
    background-color: #2b2d3e;
    border: 1px solid #3a3d52;
    border-radius: 6px;
    padding: 6px 8px;
}
QLineEdit:focus {
    border: 1px solid #4f8cff;
}
QTableWidget {
    background-color: #1e1f2b;
    alternate-background-color: #242637;
    border: none;
    selection-background-color: #3d5afe;
    selection-color: white;
}
QHeaderView::section {
    background-color: #2b2d3e;
    color: #aab0c8;
    padding: 6px;
    border: none;
    border-bottom: 2px solid #4f8cff;
    font-weight: bold;
}
QProgressBar {
    background-color: #2b2d3e;
    border: none;
    border-radius: 6px;
    min-height: 20px;
    text-align: center;
    color: white;
}
QProgressBar::chunk {
    background-color: #4f8cff;
    border-radius: 6px;
}
QPushButton#killButton {
    background-color: #d9455f;
    color: white;
    border: none;
    border-radius: 6px;
    padding: 8px 16px;
    font-weight: bold;
}
QPushButton#killButton:hover {
    background-color: #e85d75;
}
QPushButton#killButton:pressed {
    background-color: #b93550;
}
QScrollBar:vertical {
    background-color: #1e1f2b;
    width: 12px;
}
QScrollBar::handle:vertical {
    background-color: #3a3d52;
    border-radius: 6px;
    min-height: 30px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
    height: 0px;
}
)";

}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(kStyleSheet);

    MainWindow window;
    window.show();

    return app.exec();
}
