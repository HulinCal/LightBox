#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMap>
#include <QList>
#include <QScreen>
#include <QPaintEvent>
#include <QGuiApplication>
#include <QMainWindow>
#include <QWindowStateChangeEvent>
#include <QWebEngineView>

#include "drawscreen.h"
#include "toolnavigationpanel.h"

#include "pages/mainpage.h"                             //主页
#include "pages/screenrecord/screenrecord.h" //录制页面
#include "pages/video2gif.h"                            //视频转GIT
#include "pages/videocut.h"                            //视频剪切
#include "pages/removevideowatermark.h"    //视频去水印
#include "pages/addvideowatermark.h"    //视频加水印
#include "pages/videosnapshot.h"                   //视频截图

#include "pages/removephotowatermask.h"    //图片去水印

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    /**
     * @brief 搜索工具，存储到results里面，并在搜索结果窗口中显示出结果
     * @param results
     */
    void searchTools(QList<ToolButton*> &results);

    QWebEngineView *baiduWebView;//用来设置网页为百度

    DrawScreen *drawScreen;//用来截取屏幕，创建后需要立刻隐藏

    //左边工具窗口导航栏
    ToolNavigationPanel *toolNavigationPanel;

    //工具页面
    MainPage *mainPage;                     //主页

    //视频工具页面
    ScreenRecord *screenRecordPage; //录制页面
    Video2Gif       *video2GifPage;       //视频转gif页面
    VideoCut        *videoCutPage;       //视频剪切页面
    RemoveVideoWaterMark  *removeVideoWaterMaskPage; //视频去水印页面
    AddVideoWaterMark  *addVideoWaterMaskPage; //视频去水印页面
    VideoSnapshot *videoSnapshotPage;

    //图片工具页面
    RemovePhotoWaterMask        *removePhotoWaterMaskPage; //图片去水印页面

    //管理所有的工具窗口
    QList<QWidget*> pages;
public slots:
    void onPageChanged(QString);//响应页面更改
    void onToolPressed(QString); //响应主页上的工具按钮被按下
    void onButtonPressed();//响应按钮被按下
    void onGrabScreen(QRect rect = QRect(0,0,-1,-1));//抓拍屏幕
    void onGotRectScreen(QRect);//响应DrawScreen类的gotRectScreen信号（已经获取到区域）
    void onWebLoadFinished();//网页导入完成
protected:
    void paintEvent(QPaintEvent*);
    void changeEvent(QEvent*);
};
#endif // MAINWINDOW_H
