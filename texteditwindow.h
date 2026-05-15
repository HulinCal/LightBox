/**
 * 文字编辑部件
 */

#ifndef TEXTEDITWINDOW_H
#define TEXTEDITWINDOW_H

#include <QPalette>
#include <QPaintEvent>
#include <QPlainTextEdit>

#include "extensiblewindow.h"

class TextEditWindow : public ExtensibleWindow
{
    Q_OBJECT
public:
    explicit TextEditWindow(QWidget *parent = nullptr);

    QColor  textColor;//字体颜色
    QFont   textFont;//字体
    QPlainTextEdit *textEdit;

protected:
    void paintEvent(QPaintEvent*);
    //void mousePressEvent(QMouseEvent*);
    //void mouseReleaseEvent(QMouseEvent*);
    //void mouseMoveEvent(QMouseEvent*);
};

#endif // TEXTEDITWINDOW_H
