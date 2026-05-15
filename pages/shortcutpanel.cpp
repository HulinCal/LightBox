#include "shortcutpanel.h"

ShortcutPanel::ShortcutPanel(QWidget *parent)
    : QWidget{parent}
{
    screenShotButton = new QToolButton(this);
    screenShotButton->setIconSize(QSize(35,35));
    screenShotButton->setIcon(QIcon(":/images/images/screenshot.png"));
    screenShotButton->setText("屏幕截图");
    screenShotButton->setToolTip("屏幕截图");
    //screenShotButton->setStyleSheet("border:2px groove blue;border-radius:10px;");

    printScreenButton = new QToolButton(this);
    printScreenButton->setIconSize(QSize(50,50));
    printScreenButton->setIcon(QIcon(":/images/images/printscreen.png"));
    printScreenButton->setText("屏幕快照");
    printScreenButton->setToolTip("屏幕快照");
    //printScreenButton->setStyleSheet("border:2px groove blue;border-radius:10px;");

    linkLabel = new QLabel(this);
    linkLabel->setOpenExternalLinks(true);
}

void ShortcutPanel::paintEvent(QPaintEvent*)
{
    screenShotButton->setGeometry(0,0,50,50);
    printScreenButton->setGeometry(screenShotButton->geometry().right() + 10,
                                   screenShotButton->geometry().top(),
                                   screenShotButton->width(),
                                   screenShotButton->height());
    linkLabel->setGeometry(20,screenShotButton->geometry().bottom() + 10,
                                    this->width() - 10,20);
}
