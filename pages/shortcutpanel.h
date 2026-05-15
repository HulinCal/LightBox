/**
 *  用来添加快捷功能的工具按钮，例如截屏，添加到MainPage中
 */

#ifndef SHORTCUTPANEL_H
#define SHORTCUTPANEL_H

#include <QWidget>
#include <QLabel>
#include <QToolButton>
#include <QPaintEvent>

#include "globals.h"

class ShortcutPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ShortcutPanel(QWidget *parent = nullptr);

    QToolButton *printScreenButton;//屏幕快照
    QToolButton *screenShotButton;//截图按钮

    QLabel *linkLabel;//放置链接
signals:

protected:
    void paintEvent(QPaintEvent*);
};

#endif // SHORTCUTPANEL_H
