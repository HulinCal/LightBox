#include "phototoolnavigation.h"

PhotoToolNavigation::PhotoToolNavigation(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    ft.setPointSize(12);

    //去水印按钮
    removePhotoWaterMarkButton = new ToolButton("photo","图片去水印",":/images/images/toolicons/photo-remove-watermark.png",this);
    removePhotoWaterMarkButton->addKey("图片");
    removePhotoWaterMarkButton->addKey("水印");
    removePhotoWaterMarkButton->addKey("加水印");
    removePhotoWaterMarkButton->setCheckable(true);
    removePhotoWaterMarkButton->setChecked(false);
    removePhotoWaterMarkButton->setAutoRaise(true);
    removePhotoWaterMarkButton->setFont(ft);
    removePhotoWaterMarkButton->setStyleSheet("QToolButton{background-color:rgb(240,240,240);}"
                                         "QToolButton:hover{border:1px solid rgb(10,150,255);}"
                                         "QToolButton:checked{background-color:rgb(10,150,250);color:white;border:1px solid rgb(10,150,255);}");
    connect(removePhotoWaterMarkButton,SIGNAL(clicked()),this,SLOT(onButtonClicked()));
    buttons.push_back(removePhotoWaterMarkButton);
}

void PhotoToolNavigation::onButtonClicked()
{
    ToolButton *btn = dynamic_cast<ToolButton*>(sender());

    emit(pageChanged(btn->text()));

    //改变按钮颜色
    foreach (ToolButton* b, buttons)
    {
        if (b == btn)
            b->setChecked(true);
        else
            b->setChecked(false);
    }
}


void PhotoToolNavigation::paintEvent(QPaintEvent *)
{
    removePhotoWaterMarkButton->setGeometry(0,0,this->width() - 8,40);

    /*
    video2GifButton->setGeometry(screenRecordingButton->geometry().left(),
                                 screenRecordingButton->geometry().bottom() + 1,
                                 screenRecordingButton->width(),
                                 screenRecordingButton->height());
                                 */
}

