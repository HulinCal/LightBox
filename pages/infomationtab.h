#ifndef INFOMATIONTAB_H
#define INFOMATIONTAB_H

#include <QDebug>
#include <QList>
#include <QScrollArea>
#include <QToolButton>
#include <QTabWidget>
#include <QPaintEvent>

#include "../toolbutton.h"

#include "../globals.h"

/*
 * 热门工具集合
*/
class HotToolPanel : public QWidget
{
    Q_OBJECT
public:
    explicit HotToolPanel(QWidget *parent = nullptr);

    QList<QToolButton*> toolButtons;

    /**
     * @brief 添加热门工具
     * @param name:工具名，与ToolButton设置的text相对应
     * @param iconfile:对应的icon名（icon名放在资源中）
     * @param ismain:如果是真，表示是放在第一行的工具
     */
    void addHotTool(QString name,QString iconfile,bool ismain = false);

signals:
    /**
     * @brief 工具按钮按下时发送，此信号由MainPage响应，并且与MainPage的toolPressed信号链接
     * @param name:工具的名称（名称是全局唯一的）
     */
    void toolButtonPressed(QString name);

public slots:
    void onButtonClicked();

protected:
    void paintEvent(QPaintEvent*);
};

/*
 * 搜索到的工具集合
*/
class SearchedToolPanel : public QWidget
{
    Q_OBJECT
public:
    explicit SearchedToolPanel(QWidget *parent = nullptr);

    int hmargin;//高度方向的margin,设置后就不改变
    int buttonWidth;
    int buttonHeight;
    int lineNum;//每一行的个数
    QList<QToolButton*> toolButtons;

    /**
     * @brief 添加热门工具
     * @param name:工具名，与ToolButton设置的text相对应
     * @param iconfile:对应的icon名（icon名放在资源中）
     * @param ismain:如果是真，表示是放在第一行的工具
     */
    void addToolButtons(QList<ToolButton*> buttons);

signals:
    /**
     * @brief 工具按钮按下时发送，此信号由MainPage响应，并且与MainPage的toolPressed信号链接
     * @param name:工具的名称（名称是全局唯一的）
     */
    void toolButtonPressed(QString name);

public slots:
    void onButtonClicked();

protected:
    void paintEvent(QPaintEvent *event);
};


class InfomationTab : public QTabWidget
{
    Q_OBJECT
public:
    explicit InfomationTab(QWidget *parent = nullptr);

    QScrollArea *searchedToolArea;

    HotToolPanel *hotToolPanel;
    SearchedToolPanel *searchedToolPanel;

protected:
    void paintEvent(QPaintEvent*);
};

#endif // INFOMATIONTAB_H
