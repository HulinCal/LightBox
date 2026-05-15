/**
 * 左边按钮导航栏：
 * 包含页面导航栏和工具导航栏
 */

#ifndef TOOLNAVIGATIONPANEL_H
#define TOOLNAVIGATIONPANEL_H

#include <QList>
#include <QWidget>
#include <QPaintEvent>
#include <QToolButton>
#include <QScrollArea>

#include "globals.h"
#include "videotoolnavigation.h"
#include "phototoolnavigation.h"

class ToolNavigationPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ToolNavigationPanel(QWidget *parent = nullptr);

    QToolButton              *mainPageButton; //首页按钮
    QToolButton              *videoPageButton;//视频工具按钮
    QToolButton              *photoPageButton;//图片工具按钮
    QList<QToolButton*> toolButtons;

    //QScrollArea用来放入VideoToolNavation和PhotoToolNavigation
    QScrollArea *videoToolArea;
    VideoToolNavigation *videoToolNavigation;

    QScrollArea *photoToolArea;
    PhotoToolNavigation *photoToolNavigation;

signals:
    void showMainPage(QString);

public slots:
    void onButtonClicked();

protected:
    void paintEvent(QPaintEvent*);
};

#endif // TOOLNAVIGATIONPANEL_H
