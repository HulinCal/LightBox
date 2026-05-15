#ifndef MAINPAGE_H
#define MAINPAGE_H

#include <QDebug>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>
#include <QPaintEvent>
#include <QKeyEvent>
#include <QTableWidget>

#include "shortcutpanel.h"
#include "infomationtab.h"

class MainPage : public QWidget
{
    Q_OBJECT
public:
    explicit MainPage(QWidget *parent = nullptr);

    QLineEdit       *searchEdit;       //搜索输入框
    QPushButton  *searchButton;  //搜索按钮

    InfomationTab *infoTab;         //信息展示（热门工具，搜索结果....）

    ShortcutPanel *shortcutPanel; //快捷按钮
signals:
    void toolPressed(QString);//工具使用名字来表示
public slots:
    void onToolButtonPressed();
protected:
    //void closeEvent(QCloseEvent *event);
    void paintEvent(QPaintEvent*);
    void keyReleaseEvent(QKeyEvent*);
};

#endif // MAINPAGE_H
