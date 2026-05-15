#include "toolnavigationpanel.h"
#include <QDebug>


ToolNavigationPanel::ToolNavigationPanel(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(13);

    //首页按钮
    mainPageButton = new QToolButton(this);
    mainPageButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    mainPageButton->setIcon(QIcon(":/images/images/main.png"));
    mainPageButton->setCheckable(true);
    mainPageButton->setChecked(true);
    mainPageButton->setText(" 首页");
    mainPageButton->setAutoRaise(true);
    mainPageButton->setFont(ft);
    mainPageButton->setStyleSheet("QToolButton{background-color:rgb(220,220,220);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");
    connect(mainPageButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));


    /********************视频工具按钮*********************/
    videoPageButton = new QToolButton(this);
    videoPageButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    videoPageButton->setIcon(QIcon(":/images/images/video.png"));
    videoPageButton->setCheckable(true);
    videoPageButton->setChecked(false);
    videoPageButton->setText(" 视频工具");
    videoPageButton->setAutoRaise(true);
    videoPageButton->setFont(ft);
    videoPageButton->setStyleSheet("QToolButton{background-color:rgb(220,220,220);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");
    connect(videoPageButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));


    /********************图片工具按钮*********************/
    photoPageButton = new QToolButton(this);
    photoPageButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    photoPageButton->setIcon(QIcon(":/images/images/audio.png"));
    photoPageButton->setCheckable(true);
    photoPageButton->setChecked(false);
    photoPageButton->setText(" 图片工具");
    photoPageButton->setAutoRaise(true);
    photoPageButton->setFont(ft);
    photoPageButton->setStyleSheet("QToolButton{background-color:rgb(220,220,220);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");
    connect(photoPageButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));

    toolButtons.push_back(mainPageButton);
    toolButtons.push_back(videoPageButton);
    toolButtons.push_back(photoPageButton);

    //视频和图片的滚动区域
    videoToolArea = new QScrollArea(this);
    videoToolNavigation = new VideoToolNavigation(videoToolArea);
    videoToolNavigation->setGeometry(0,0,NAVIGATION_WIDTH - 2,6*40);//有几个就乘以几
    videoToolArea->setWidget(videoToolNavigation);


    photoToolArea = new QScrollArea(this);
    photoToolArea->setStyleSheet("border:0px;");
    //photoToolArea->setStyleSheet(_styleStr);
    photoToolNavigation = new PhotoToolNavigation(photoToolArea);
    photoToolNavigation->setGeometry(0,0,NAVIGATION_WIDTH - 2,40);
    photoToolNavigation->setVisible(true);
    photoToolArea->setWidget(photoToolNavigation);


    //视频图片工具区域滚动条样式
    QString _scrollStyle =
            //水平样式--宽度设置为0：隐藏
            "QScrollArea{border:none;background-color:transparent;}"
            "QScrollArea QScrollBar:horizontal{width:0px;background:transparent;margin:0px,1px,0px,1px;padding-top:0px;padding-bottom:0px;border-radius:2px;}"
            "QScrollArea QScrollBar::handle:horizontal{background:#00ffff;border-radius:2px;}"
            "QScrollArea QScrollBar::handle:horizontal:hover{background:#47d5d5;border-radius:2px;}"
            "QScrollArea QScrollBar::add-page:horizontal,QScrollBar::sub-page:horizontal{background:transparent;border-radius:2px;}"
            "QScrollArea QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{height:0px;width:0px;}"

            //垂直样式
            "QScrollArea QScrollBar:vertical{width:8px;background:transparent;margin:0px,1px,0px,1px;padding-top:0px;padding-bottom:0px;border-radius:2px;}"
            "QScrollArea QScrollBar::handle:vertical{width:8px;background:rgb(230,230,230);border-radius:4px;}"
            "QScrollArea QScrollBar::handle:vertical:hover{background:rgba(69, 178, 255,90%);border-radius:4px;}"
            "QScrollArea QScrollBar::add-page:vertical,QScrollBar::sub-page:vertical{background:transparent;border-radius:2px;}"
            "QScrollArea QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0px;width:0px;}";

    videoToolArea->setStyleSheet(_scrollStyle);
    photoToolArea->setStyleSheet(_scrollStyle);
}

void ToolNavigationPanel::onButtonClicked()
{
    QToolButton *btn = dynamic_cast<QToolButton*>(sender());

    qDebug()<<"ToolNavigationPanel::onButtonClicked";

    //主页按钮
    if (btn == mainPageButton)
    {
        //发生显示主页的信号，由MainWindow::onPageChanged处理
        emit(showMainPage("主页首页"));
    }

    //视频工具按钮
    if (btn == videoPageButton)
    {
        if (videoToolArea->isHidden())
            videoToolArea->show();
        else
            videoToolArea->hide();
    }

    //图片工具按钮
    if (btn == photoPageButton)
    {
        if (photoToolArea->isHidden())
            photoToolArea->show();
        else
            photoToolArea->hide();
    }

    //改变按钮颜色
    foreach (QToolButton* b, toolButtons) {
        if (b == btn)
            b->setChecked(true);
        else
            b->setChecked(false);
    }
}

void ToolNavigationPanel::paintEvent(QPaintEvent *)
{
    mainPageButton->setGeometry(1,1,this->width() - 1,40);
    videoPageButton->setGeometry(mainPageButton->geometry().left(),
                                                       mainPageButton->geometry().bottom() + 1,
                                                       mainPageButton->width(),
                                                       mainPageButton->height());

    if (videoToolArea->isHidden())
    {
        photoPageButton->setGeometry(videoPageButton->geometry().left(),
                                                           videoPageButton->geometry().bottom() + 1,
                                                           videoPageButton->width(),
                                                           mainPageButton->height());

    }
    else
    {
        videoToolArea->setGeometry(videoPageButton->geometry().left(),
                                                           videoPageButton->geometry().bottom() + 1,
                                                           videoPageButton->width(),
                                                           videoPageButton->height() * 5);

        photoPageButton->setGeometry(videoToolArea->geometry().left(),
                                                           videoToolArea->geometry().bottom() + 1,
                                                           videoToolArea->width(),
                                                           mainPageButton->height());
    }

    photoToolArea->setGeometry(photoPageButton->geometry().left(),
                                                   photoPageButton->geometry().bottom() + 1,
                                                   photoPageButton->width(),
                                                   photoPageButton->height() * 2);
}
