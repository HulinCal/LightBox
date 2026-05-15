#include "texteditwindow.h"

TextEditWindow::TextEditWindow(QWidget *parent) : ExtensibleWindow(parent)
{
    textColor = Qt::red;
    textFont = QFont("Timers",15, QFont::Bold);

    QPalette palette;
    palette.setColor(QPalette::Text,textColor);

    textEdit = new QPlainTextEdit(this);
    textEdit->setPalette(palette);
    textEdit->setFont(textFont);
    textEdit->setContextMenuPolicy(Qt::NoContextMenu);//禁止右键
    textEdit->setStyleSheet("border:0px;background-color:transparent;");
}

void TextEditWindow::paintEvent(QPaintEvent *e)
{
    textEdit->setGeometry(this->handleSize,this->handleSize,this->width() - 2*this->handleSize,this->height() - 2 * this->handleSize);

    ExtensibleWindow::paintEvent(e);
}
