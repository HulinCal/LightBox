#include "mainwindow.h"
#include <QDebug>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    //创建的文件存储位置(桌面路径)
    FILE_DIRECTORY = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    FILE_DIRECTORY += "/光影魔盒-文件夹";//在桌面上创建一个lightbox的文件夹

    if (!QDir(FILE_DIRECTORY).exists())
        QDir().mkdir(FILE_DIRECTORY);

    /** *********字体名与字体family,字体名与字体文件映射的初始化****** **/
    gFontNameFontFamilyMap["宋体"] = "SimSun";
    gFontFamilyFontFileMap["SimSun"] = "simsun.ttc";

    gFontNameFontFamilyMap["黑体"] = "SimHei";
    gFontFamilyFontFileMap["SimHei"] = "simhei.ttf";

    gFontNameFontFamilyMap["微软雅黑"] = "Microsoft Yahei";
    gFontFamilyFontFileMap["Microsoft Yahei"] = "msyhbd.ttc";

    gFontNameFontFamilyMap["楷体"] = "KaiTi";
    gFontFamilyFontFileMap["KaiTi"] = "simkai.ttf";

    gFontNameFontFamilyMap["华文楷体"] = "STKaiti";
    gFontFamilyFontFileMap["STKaiti"] = "STKAITI.TTF";

    gFontNameFontFamilyMap["华文仿宋"] = "STFangsong";
    gFontFamilyFontFileMap["STFangsong"] = "STFANGSO.TTF";

    gFontNameFontFamilyMap["华文琥珀"] = "STHupo";
    gFontFamilyFontFileMap["STHupo"] = "STHUPO.TTF";

    gFontNameFontFamilyMap["华文隶书"] = "STLiti";
    gFontFamilyFontFileMap["STLiti"] = "STLITI.TTF";

    gFontNameFontFamilyMap["华文行楷"] = "STXingkai";
    gFontFamilyFontFileMap["STXingkai"] = "STXINGKA.TTF";
    /***********字体名与字体family,字体名与字体文件映射的初始化********/

    resize(900,550);

    setWindowTitle("光影魔盒                      技术支持 / 定制:QQ-3352885695"); //设置窗口标题
    setWindowIcon(QIcon(":/images/images/logo.png"));//设置窗口图标

    //用于确定抓取屏幕范围的类
    drawScreen = new DrawScreen;
    connect(drawScreen,&DrawScreen::gotRectScreen,this,&MainWindow::onGotRectScreen);
    drawScreen->hide();

    //左边导航栏
    toolNavigationPanel = new ToolNavigationPanel(this);
    connect(toolNavigationPanel,SIGNAL(showMainPage(QString)),this,SLOT(onPageChanged(QString)));
    connect(toolNavigationPanel->videoToolNavigation,SIGNAL(pageChanged(QString)),this,SLOT(onPageChanged(QString)));
    connect(toolNavigationPanel->photoToolNavigation,SIGNAL(pageChanged(QString)),this,SLOT(onPageChanged(QString)));

    /** **** 左边导航栏创建以后就可以确定工具名--工具按钮及工具名--图标的对应关系* **/
    //工具名和工具按钮对应表(视频)
    for (int i = 0;i < toolNavigationPanel->videoToolNavigation->buttons.size();i ++)
    {
        ToolButton *_btn = toolNavigationPanel->videoToolNavigation->buttons.at(i);
        gNameToolButtonMap[_btn->text()] = _btn;
    }

    //工具名和工具按钮对应表(图片)
    for (int i = 0;i < toolNavigationPanel->photoToolNavigation->buttons.size();i ++)
    {
        ToolButton *_btn = toolNavigationPanel->photoToolNavigation->buttons.at(i);
        gNameToolButtonMap[_btn->text()] = _btn;
    }

    //工具名和图标名对应表(视频)
    for (int i = 0;i < toolNavigationPanel->videoToolNavigation->buttons.size();i ++)
    {
        ToolButton *_btn = toolNavigationPanel->videoToolNavigation->buttons.at(i);
        gNameIconMap[_btn->text()] = _btn->iconName;
    }

    //工具名和图标名对应表(图片)
    for (int i = 0;i < toolNavigationPanel->photoToolNavigation->buttons.size();i ++)
    {
        ToolButton *_btn = toolNavigationPanel->photoToolNavigation->buttons.at(i);
        gNameIconMap[_btn->text()] = _btn->iconName;
    }


    //主页
    mainPage = new MainPage(this);
    connect(mainPage,SIGNAL(toolPressed(QString)),this,SLOT(onToolPressed(QString)));
    connect(mainPage->searchButton,SIGNAL(pressed()),this,SLOT(onButtonPressed()));   
    pages.push_back(mainPage);

    //录制页面
    screenRecordPage = nullptr;//点击时创建
    video2GifPage = nullptr;
    videoCutPage  = nullptr;
    removeVideoWaterMaskPage = nullptr;
    videoSnapshotPage = nullptr;

    removePhotoWaterMaskPage = nullptr;
    addVideoWaterMaskPage       = nullptr;

    //链接百度网页
    baiduWebView = new QWebEngineView(this);
    baiduWebView->hide();
    connect(baiduWebView,&QWebEngineView::loadFinished,this,&MainWindow::onWebLoadFinished);
    //baiduWebView->load(QUrl("http://www.baidu.com"));
}

MainWindow::~MainWindow()
{
}

void MainWindow::searchTools(QList<ToolButton*> &results)
{
    //根据关键字搜索工具按钮(暂时只处理一个)
    QString _key = mainPage->searchEdit->text().trimmed();

    //搜索视频工具按钮
    foreach(ToolButton *btn , toolNavigationPanel->videoToolNavigation->buttons)
    {
        //还没加入这个工具按钮
        if (!results.contains(btn))
        {
            if (btn->keys.contains(_key) || _key.contains(btn->toolName))
                results.push_back(btn);
        }
    }

    //搜索图片工具按钮
    foreach(ToolButton *btn , toolNavigationPanel->photoToolNavigation->buttons)
    {
        //还没加入这个工具按钮
        if (!results.contains(btn))
        {
            if (btn->keys.contains(_key) || _key.contains(btn->toolName))
                results.push_back(btn);
        }
    }
}

void MainWindow::onPageChanged(QString name)
{
    //先隐藏所有的页面
    foreach(QWidget* page,pages)
        page->hide();

    this->setWindowTitle(name + "                   技术支持 / 定制:   QQ-3352885695");

    //清除历史选择
    foreach(QToolButton *btn,toolNavigationPanel->videoToolNavigation->buttons)
        btn->setChecked(false);

    foreach(QToolButton *btn,toolNavigationPanel->photoToolNavigation->buttons)
        btn->setChecked(false);

    /** **********************************************
     * 根据所选工具按钮显示对应的窗口
     ***********************************************/
    /*******************首页按钮*******************/
    if (name.contains("首页"))
    {
        this->setWindowTitle("首页                         技术支持 / 定制:QQ-3352885695");

        mainPage->show();
    }
    /*******************首页按钮*******************/

    /*******************视频工具按钮*******************/
    if (name.contains("屏幕录像"))
    {
        if (screenRecordPage == nullptr)
        {
            screenRecordPage = new ScreenRecord(this);
            pages.push_back(screenRecordPage);
        }
        screenRecordPage->show();
    }

    if (name.contains("视频转GIF"))
    {
        if (video2GifPage == nullptr)
        {
            video2GifPage = new Video2Gif(this);
            pages.push_back(video2GifPage);
        }
        video2GifPage->show();
    }

    if (name.contains("视频剪切"))
    {
        if (videoCutPage == nullptr)
        {
            videoCutPage = new VideoCut(this);
            pages.push_back(videoCutPage);
        }
        videoCutPage->show();
    }

    if (name.contains("视频去水印"))
    {
        if (removeVideoWaterMaskPage == nullptr)
        {
            removeVideoWaterMaskPage = new RemoveVideoWaterMark(this);
            pages.push_back(removeVideoWaterMaskPage);
        }
        removeVideoWaterMaskPage->show();
    }

    if (name.contains("视频加水印"))
    {
        if (addVideoWaterMaskPage == nullptr)
        {
            addVideoWaterMaskPage = new AddVideoWaterMark(this);
            pages.push_back(addVideoWaterMaskPage);
        }
        addVideoWaterMaskPage->show();
    }


    if (name.contains("视频截图"))
    {
        if (videoSnapshotPage == nullptr)
        {
            videoSnapshotPage = new VideoSnapshot(this);
            pages.push_back(videoSnapshotPage);
        }
        videoSnapshotPage->show();
    }

    /*******************视频工具按钮*******************/

    /*******************图片工具按钮*******************/
    if (name.contains("图片去水印"))
    {
        if (removePhotoWaterMaskPage == nullptr)
        {
            removePhotoWaterMaskPage = new RemovePhotoWaterMask(this);
            pages.push_back(removePhotoWaterMaskPage);
        }
        removePhotoWaterMaskPage->show();
    }
    /*******************图片工具按钮*******************/
}

void MainWindow::onGrabScreen(QRect rect)
{
    //QList<QScreen*> screens =  QGuiApplication::screens();
    //QScreen *screen = screens.at(0);
    //this->pixmap = screen->grabWindow(0,0,0,-1,-1);

    QScreen *screen = QGuiApplication::primaryScreen();
    QImage image = screen->grabWindow(0,rect.left(),rect.top(),rect.width(),rect.height()).toImage();

    //根据当前时间确定文件名
    QString _name = QDateTime::currentDateTime().toString("MM-dd  hh：mm：ss");//后面两个冒号是中文的

    //存储图片
    saveImageFile(image,FILE_DIRECTORY,_name,"jpg");

    //设置文件存储位置信息
    //mainPage->shortcutPanel->linkLabel->setText("<a style='color:blue; text-decoration: none' href=\"file:///C:/Tool/instruction.txt\">相关说明");
    QString _info = "文件名:" + _name + ".jpg ";
    _info += "  存储位置:";
    _info += "<a href=\"file:///";//C:/Tool/instruction.txt\">相关说明";
    _info += FILE_DIRECTORY;
    _info +="\">";
    _info += FILE_DIRECTORY;

    mainPage->shortcutPanel->linkLabel->setText(_info);

    //恢复窗口显示
    this->showNormal();
}

void MainWindow::onGotRectScreen(QRect rect)
{
    //隐藏drawScreen
    drawScreen->hide();

    //根据截取的区域抓取屏幕
    onGrabScreen(rect);

    //显示主窗口的代码在onGrabScreen里面
}

void MainWindow::onToolPressed(QString name)
{
    /**点击右边热点工具按钮或者搜索到的工具按钮时响应**/
    if (gNameToolButtonMap.contains(name))
        gNameToolButtonMap.value(name)->clicked();

    /**下面的信号是从快捷工具按钮而来，还没有对应的工具按钮**/
    if (name.contains("屏幕截图"))
    {
        //先隐藏后最小化显示，才能保证正常画框
        this->hide();
        this->showMinimized();

        //0.5秒后显示drawScreen,drawScreen会响应显示信号，然后抓取屏幕图片
        QTimer::singleShot(500,drawScreen,SLOT(show()));
    }

    if (name.contains("屏幕快照"))
    {
        //先把当前窗口隐藏，然后再打印屏幕
        //注意：先隐藏后最小化显示，才能保证正常画框
        this->hide();
        this->showMinimized();

        //这里设置0.1秒后再打印
        QTimer::singleShot(100,this,SLOT(onGrabScreen()));       
    }
}

void MainWindow::onButtonPressed()
{
    QObject *_sender = sender();

    //搜索按钮
    if (_sender == mainPage->searchButton)
    {
        //移除当前的widget
        mainPage->infoTab->searchedToolArea->takeWidget();

        //搜索结果
        QList<ToolButton*> _searched;
        searchTools(_searched);

        QString _text = "搜索结果(" + QString::number(_searched.size()) + "个)";
        mainPage->infoTab->searchedToolPanel->addToolButtons(_searched);
        mainPage->infoTab->addTab(mainPage->infoTab->searchedToolArea,_text);
        mainPage->infoTab->setCurrentIndex(1);

        //根据_searched的个数设置searchedToolPanel的高度
        int _lines = _searched.size() / mainPage->infoTab->searchedToolPanel->lineNum + 1;
        int _height = _lines * mainPage->infoTab->searchedToolPanel->buttonHeight;
        _height += (_lines + 1) * mainPage->infoTab->searchedToolPanel->hmargin;

        mainPage->infoTab->searchedToolPanel->setGeometry(0,0,
                                                          mainPage->infoTab->searchedToolArea->width(),
                                                          _height);

        //注意：需要在设置好searchedToolPanel的宽度和高度后才能调用setWidget
        mainPage->infoTab->searchedToolArea->setWidget(mainPage->infoTab->searchedToolPanel);
    }
}

void MainWindow::onWebLoadFinished()
{
    QWebEngineView* _view = dynamic_cast<QWebEngineView*>(sender());
    if (_view == baiduWebView)
    {
        qDebug()<<"导入百度网页完成";
    }
}

void MainWindow::paintEvent(QPaintEvent *)
{
    toolNavigationPanel->setGeometry(1,1,NAVIGATION_WIDTH - 1,this->height());

    //主页
    mainPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                            this->width() - toolNavigationPanel->width(),
                                            this->height());

    //录制页面
    if (screenRecordPage != nullptr)
        screenRecordPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());

    //视频转Gif
    if (video2GifPage != nullptr)
        video2GifPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());

    //视频剪切
    if (videoCutPage != nullptr)
        videoCutPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());

    //视频去水印
    if (removeVideoWaterMaskPage != nullptr)
        removeVideoWaterMaskPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());

    //视频加水印
    if (addVideoWaterMaskPage != nullptr)
        addVideoWaterMaskPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());


    //视频截图
    if (videoSnapshotPage != nullptr)
        videoSnapshotPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());

    //图片去水印
    if (removePhotoWaterMaskPage != nullptr)
        removePhotoWaterMaskPage->setGeometry(toolNavigationPanel->geometry().right(),0,
                                                this->width() - toolNavigationPanel->width(),
                                                this->height());
}

void MainWindow::changeEvent(QEvent* event)
{
    if(QEvent::WindowStateChange == event->type())
    {
          QWindowStateChangeEvent * stateEvent = dynamic_cast<QWindowStateChangeEvent*>(event);
          if(Q_NULLPTR != stateEvent){
              //如果旧状态是最小化（ScreenRecord::replyButtonPressed函数中，将MainWindow最小化了）
              if(Qt::WindowMinimized == stateEvent->oldState())
              {
                  //screenRecordPage初始化是nullptr,recording是true表示正在录屏
                  if (screenRecordPage != nullptr && recording)
                  {
                      //如果是区域录屏给开始按钮发送按下信号
                      if (rectRecording)
                        emit(screenRecordPage->startButton->pressed());
                  }
              }
          }
      }
      QMainWindow::changeEvent(event);
}
