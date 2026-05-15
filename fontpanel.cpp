#include "fontpanel.h"

FontPanel::FontPanel(QWidget *parent)
    : QWidget{parent}
{
    QFont ft;
    QPalette pal;

    this->color  = QColor(255, 0, 0,255);

    //字体
    familyComboBox = new QComboBox(this);
    familyComboBox->addItem("宋体");
    familyComboBox->addItem("黑体");
    familyComboBox->addItem("微软雅黑");
    familyComboBox->addItem("楷体");
    familyComboBox->addItem("华文仿宋");
    familyComboBox->addItem("华文琥珀");
    familyComboBox->addItem("华文楷体");
    familyComboBox->addItem("华文行楷");
    familyComboBox->addItem("华文隶书");

    //颜色
    colorButton = new QPushButton(this);
    colorButton->setFlat(true);
    colorButton->setToolTip("字体颜色");
    pal.setColor(QPalette::Button, this->color);//不能用QPalette::Background
    colorButton->setAutoFillBackground(true);
    colorButton->setPalette(pal);
    connect(colorButton,&QPushButton::pressed,this,&FontPanel::onButtonPressed);

    //字体大小
    ft.setPointSize(8);
    sizeLabel = new QLabel("大小",this);
    sizeLabel->setFont(ft);
    sizeSlider = new QSlider(Qt::Horizontal,this);
    sizeSlider->setFont(ft);
    sizeSlider->setRange(1,100);
    sizeSlider->setValue(20);

    //透明度
    ft.setPointSize(8);
    alphaLabel = new QLabel("透明度",this);
    alphaLabel->setFont(ft);
    alphaSlider = new QSlider(Qt::Horizontal,this);
    alphaSlider->setFont(ft);
    alphaSlider->setRange(0,100);
    alphaSlider->setValue(100);
}

void FontPanel::onButtonPressed()
{
    QObject *_sender = sender();

    if (_sender == colorButton)
    {
        QColor _color = QColorDialog::getColor(Qt::red,nullptr,"选择颜色");
        if (_color != this->color)
        {
            this->color = _color;

            //更改颜色按钮颜色
            QPalette pal;
            pal.setColor(QPalette::Button, this->color);//不能用QPalette::Background
            colorButton->setPalette(pal);

            emit(colorChanged(this->color));
        }
    }
}

void FontPanel::hideComboBox()
{
    familyComboBox->hide();

    //更改button
    colorButton->setFlat(false);
    colorButton->setText("导入水印图");
    colorButton->setAutoFillBackground(false);
    disconnect(colorButton,&QPushButton::pressed,this,&FontPanel::onButtonPressed);

    //更改大小Slider
    sizeSlider->setValue(30);

    repaint();
}

void FontPanel::paintEvent(QPaintEvent*)
{
    //字体
    familyComboBox->setGeometry(0,0,80,25);

    //颜色
    if (familyComboBox->isHidden())
        colorButton->setGeometry(20,0,100,25);
    else
        colorButton->setGeometry(familyComboBox->geometry().right() + 20,
                                  familyComboBox->geometry().top(),
                                  familyComboBox->height(),
                                  familyComboBox->height());

    //大小
    sizeLabel->setGeometry(colorButton->geometry().right() + 20,
                           colorButton->geometry().top(),30,30);
    sizeSlider->setGeometry(sizeLabel->geometry().right() + 1,
                              sizeLabel->geometry().top() + 8,60,
                              16);

    //透明度
    alphaLabel->setGeometry(sizeSlider->geometry().right() + 20,
                              sizeLabel->geometry().top(),35,
                              sizeLabel->height());
    alphaSlider->setGeometry(alphaLabel->geometry().right() + 1,
                              alphaLabel->geometry().top() + 8,60,
                              sizeSlider->height());
}
