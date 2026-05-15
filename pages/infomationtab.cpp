#include "infomationtab.h"

/** ==============HotToolPanel=========== **/
HotToolPanel::HotToolPanel(QWidget *parent)
    : QWidget{parent}
{
    toolButtons.clear();

    /** 注意：
     * 第一行三个，第二行第三行各五个，
     * 个数不能改变，否则需要更改paintEvent里面的布局
     **/
    //第一行三个
    addHotTool("屏幕录像",":/images/images/toolicons/record-w.png",true);
    addHotTool("视频转GIF",":/images/images/toolicons/video2gif-w.png",true);
    addHotTool("视频剪切",":/images/images/toolicons/video-trim-w.png",true);

    //后面两行每一行五个,一共10个，注意这个是固定的，不要更改,
    //如果改变个数需要更改paintEvent里面的代码
    QList<QString> _toolNames;
    _toolNames<<"视频去水印"<<"视频加水印"<<"视频截图"<<"图片去水印"<<"图片去水印"
                      <<"图片去水印"<<"图片去水印"<<"图片去水印"<<"图片去水印"<<"图片去水印";
    foreach (QString _name,_toolNames)
        addHotTool(_name,gNameIconMap[_name],false);
}

void HotToolPanel::addHotTool(QString name,QString iconfile,bool ismain)
{
    QToolButton *btn = new QToolButton(this);
    connect(btn,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    btn->setIcon(QIcon(iconfile));
    btn->setText(name);

    //设置按钮的布局方式为文字在下方
    btn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    //设置按钮大小调整为内容适应
    btn->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    //去掉3D效果
    btn->setAutoRaise(true);

    if (ismain)
    {
        btn->setIconSize(QSize(80,80));
        btn->setStyleSheet("QToolButton{color:rgb(255,255,255);font-size:15px;background-color:rgb(50,150,255);}"
                                        "QToolButton{border-radius:6px;}"
                                        "QToolButton{padding-top:15px;}"
                                       "QToolButton:hover{border:0px solid rgb(10,100,200);padding-top:15px;padding-bottom:0px;background-color:rgb(50,130,255);}"
                                       "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");
    }
    else
    {
        btn->setIconSize(QSize(40,40));
        btn->setStyleSheet("QToolButton{color:rgb(10,10,0);font-size:12px;background-color:rgb(240,240,240);}"
                                        "QToolButton{border-radius:6px;}"
                                        "QToolButton{padding-top:8px;}"
                                       "QToolButton:hover{border:0px solid rgb(220,220,220);padding-top:8px;padding-bottom:0px;background-color:rgb(220,220,220);}"
                                       "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");
    }

    toolButtons.push_back(btn);
}

void HotToolPanel::onButtonClicked()
{
    QToolButton *_btn = dynamic_cast<QToolButton*>(sender());
    emit(toolButtonPressed(_btn->text().trimmed()));
}

void HotToolPanel::paintEvent(QPaintEvent*)
{
    int _top = 20;
    int _left = 20;
    int _wmargin = 20,_hmargin = 15;
    int _lwidth = 180,_lheight = 120; // 大的和小的工具的尺寸，设置后就不改了
    int _mwidth = 120,_mheight = 80;

    //高度方向的margin
    if (this->height() > 4 * _hmargin + _lheight + 2 * _mheight)
    {
        _hmargin = (this->height() - _lheight - 2 * _mheight) / 4.0;
        _top = _hmargin;
    }

    /***************第一行（3个）*****************/
    if (this->width() > 4*_wmargin + 3*_lwidth)
    {
        _wmargin = (this->width() - 3 * _lwidth ) / 4.0;
        _left = _wmargin;
    }

    for (int i = 0;i < 3;i ++)
    {
        QToolButton *b = toolButtons.at(i);
        b->setGeometry(_left,_top,_lwidth,_lheight);

        _left = _left + _lwidth + _wmargin;
    }

    /***************第二行（五个）*****************/
    _top = _top + _lheight + _hmargin;
    _left = 20;
    _wmargin = 15;

    if (this->width() > 6*_wmargin + 5*_mwidth)
    {
        _wmargin = (this->width() - 5 * _mwidth ) / 6.0;
        _left = _wmargin;
    }

    for (int i = 3;i < 8;i ++)
    {
        QToolButton *b = toolButtons.at(i);
        b->setGeometry(_left,_top,_mwidth,_mheight);

        _left = _left + _mwidth + _wmargin;
    }

    /***************第三行（5个）*****************/
    _left = _wmargin;
    _top = _top + _mheight + _hmargin;
    for (int i = 8;i < 13;i ++)
    {
        QToolButton *b = toolButtons.at(i);
        b->setGeometry(_left,_top,_mwidth,_mheight);

        _left = _left + _mwidth + _wmargin;
    }
}
/** ==============HotToolPanel=========== **/


/** ==============SearchedToolPanel=========== **/
SearchedToolPanel::SearchedToolPanel(QWidget *parent)
    : QWidget{parent}
{
    toolButtons.clear();

    hmargin = 15;
    buttonWidth = 120;
    buttonHeight = 80;
    lineNum = 4;

    setAutoFillBackground(true);
}

void SearchedToolPanel::addToolButtons(QList<ToolButton*> buttons)
{
    if (!toolButtons.isEmpty())
    {
        foreach(QToolButton *btn,toolButtons)
        {
            btn->deleteLater();
            btn = nullptr;
        }
        toolButtons.clear();
    }

    if (buttons.isEmpty())
        return;

    foreach (ToolButton *tb, buttons)
    {
        QToolButton *btn = new QToolButton(this);
        connect(btn,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
        btn->setIcon(QIcon(gNameIconMap[tb->text()]));
        btn->setText(tb->text());

        //设置按钮的布局方式为文字在下方
        btn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

        //设置按钮大小调整为内容适应
        btn->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

        //去掉3D效果
        btn->setAutoRaise(true);

        btn->setIconSize(QSize(40,40));
        btn->setStyleSheet("QToolButton{color:rgb(10,10,0);font-size:12px;background-color:rgb(240,240,240);}"
                                        "QToolButton{border-radius:6px;}"
                                        "QToolButton{padding-top:8px;}"
                                       "QToolButton:hover{border:0px solid rgb(220,220,220);padding-top:8px;padding-bottom:0px;background-color:rgb(220,220,220);}"
                                       "QToolButton:checked{background-color:rgb(220,220,220);border:1px solid rgb(10,150,255);}");

        btn->show();//必须要显示出来

        toolButtons.push_back(btn);
    }

    //每个工具按钮的位置
    int _top;
    int _left = 20;
    int _wmargin = 20;

    if (toolButtons.isEmpty())
        return;

    //宽度方向的margin
    if (this->width() > (lineNum + 1) * _wmargin + lineNum  * buttonWidth)
    {
        _wmargin = (this->width() - lineNum  * buttonWidth) / (lineNum + 1.0);
        _left = _wmargin;
    }


    int _cn = 0;
    int _lines = toolButtons.size() / lineNum;//行数（0表示第一行）
    for (int i = 0;i <= _lines;i ++ )
    {
        _left = 20;
        _top = hmargin * (i + 1) + i * buttonHeight;

        for (int j = 0;j < lineNum;j ++)
        {
            _cn = i * lineNum + j;
            if (_cn < toolButtons.size())
            {
                QToolButton *_btn = toolButtons.at(_cn);
                _btn->setGeometry(_left,_top,buttonWidth,buttonHeight);
                _left = _left + _wmargin + buttonWidth;

                qDebug()<<_cn;
            }
        }
    }
}

void SearchedToolPanel::onButtonClicked()
{
    QToolButton *_btn = dynamic_cast<QToolButton*>(sender());
    emit(toolButtonPressed(_btn->text().trimmed()));
}

void SearchedToolPanel::paintEvent(QPaintEvent*)
{
    //每个工具按钮的位置
    int _top;
    int _left = 20;
    int _wmargin = 20;

    if (toolButtons.isEmpty())
        return;

    //宽度方向的margin
    if (this->width() > (lineNum + 1) * _wmargin + lineNum  * buttonWidth)
    {
        _wmargin = (this->width() - lineNum  * buttonWidth) / (lineNum + 1.0);
        _left = _wmargin;
    }


    int _cn = 0;
    int _lines = toolButtons.size() / lineNum;//行数（0表示第一行）
    for (int i = 0;i <= _lines;i ++ )
    {
        _left = 20;
        _top = hmargin * (i + 1) + i * buttonHeight;

        for (int j = 0;j < lineNum;j ++)
        {
            _cn = i * lineNum + j;
            if (_cn < toolButtons.size())
            {
                QToolButton *_btn = toolButtons.at(_cn);
                _btn->setGeometry(_left,_top,buttonWidth,buttonHeight);
                _left = _left + _wmargin + buttonWidth;
            }
        }
    }
}
/** ==============HotToolPanel=========== **/



/** ==============InfomationTab=========== **/
InfomationTab::InfomationTab(QWidget *parent)
    : QTabWidget{parent}
{
    this->setStyleSheet("QTabBar::tab{"
                            "background-color: white;"
                            "font-size:10pt;"
                            "color:black;"    /*设置tab中的文本的颜色*/
                            "border-top-left-radius: 8px;"    /*设置tab的边框的圆角（左上圆角）*/
                            "border-top-right-radius: 8px;"    /*设置tab的边框的圆角（右上圆角）*/
                            "min-width: 100px;"
                            "min-height: 15px;"
                            "padding: 5px;}"

                            "QTabBar::tab:selected{"
                            "color:white;"
                            "background-color: rgb(50, 150, 255);}"

                            "QTabBar::tab:hover:!selected {"
                            "background-color: rgba(108, 117, 125,80);}"
                            );

    hotToolPanel = new HotToolPanel(this);

    searchedToolArea = new QScrollArea(this);
    searchedToolArea->hide();
    searchedToolPanel = new SearchedToolPanel(searchedToolArea);
    //searchedToolArea->setWidget(searchedToolPanel);
    //searchedToolPanel ->setGeometry(0,0,600,100);//有几个就乘以几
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

    searchedToolArea->setStyleSheet(_scrollStyle);

    addTab(hotToolPanel,"热门工具");
}

void InfomationTab::paintEvent(QPaintEvent*)
{
    searchedToolArea->setGeometry(0,0,this->width() - 10,this->height());

    //高度不变，宽度跟随
    //searchedToolPanel->setGeometry(0,0,searchedToolArea->width(),searchedToolPanel->height());
}
/** ==============InfomationTab=========== **/
