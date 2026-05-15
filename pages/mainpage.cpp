#include "mainpage.h"

MainPage::MainPage(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(15);

    /*搜索输入框及搜索按钮*/
    searchEdit = new QLineEdit(this);
    searchEdit->setFont(ft);

    searchButton = new QPushButton(this);
    searchButton->setIcon(QIcon(":/images/images/search.png"));

    shortcutPanel = new ShortcutPanel(this);
    connect(shortcutPanel->printScreenButton,SIGNAL(pressed()),SLOT(onToolButtonPressed()));
    connect(shortcutPanel->screenShotButton,SIGNAL(pressed()),SLOT(onToolButtonPressed()));

    /*信息窗口*/
    infoTab = new InfomationTab(this);
    connect(infoTab->hotToolPanel,SIGNAL(toolButtonPressed(QString)),this,SIGNAL(toolPressed(QString)));
    connect(infoTab->searchedToolPanel,SIGNAL(toolButtonPressed(QString)),this,SIGNAL(toolPressed(QString)));
}

void MainPage::onToolButtonPressed()
{
    QToolButton* _btn = dynamic_cast<QToolButton*>(sender());
    emit(toolPressed(_btn->text()));
}

void MainPage::paintEvent(QPaintEvent*)
{
    /*搜索输入框位置*/
    searchEdit->setGeometry(100,10,this->width() - 200,40);

    /*搜索按钮位置*/
    searchButton->setGeometry(searchEdit->geometry().right() + 5,
                                            searchEdit->geometry().top() + 5,
                                            30,30);

    shortcutPanel->setGeometry(10,this->height() - 80,this->width(),80);

    //信息窗口
    infoTab->setGeometry(shortcutPanel->geometry().left(),
                                         searchEdit->geometry().bottom() + 10,
                                         this->width() - 20,
                                         shortcutPanel->geometry().top() - 5 - searchEdit->geometry().bottom() - 10);
}

void MainPage::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Return)
    {
        //搜索按下
        if (searchEdit->hasFocus())
            this->searchButton->pressed();
    }
}
