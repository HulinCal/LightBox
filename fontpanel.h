/**
 * 用来调整字体的类：大小，颜色，透明度，字体类型
 */

#ifndef FONTPANEL_H
#define FONTPANEL_H

#include <QWidget>
#include <QLabel>
#include <QSlider>
#include <QPalette>
#include <QPaintEvent>
#include <QComboBox>
#include <QPushButton>
#include <QColorDialog>
#include <QDebug>
#include <QFileDialog>

class FontPanel : public QWidget
{
    Q_OBJECT
public:
    explicit FontPanel(QWidget *parent = nullptr);

    //隐藏familyComboBox（用来作为控制图片的）
    void hideComboBox();

    //字体family
    QComboBox *familyComboBox;

    //颜色
    QColor color;
    QPushButton *colorButton;

    //大小
    QLabel *sizeLabel;
    QSlider *sizeSlider;

    //透明度
    QLabel *alphaLabel;
    QSlider *alphaSlider;
signals:
    void colorChanged(QColor);
    void nameChanged(QString);//字体存储位置

public slots:
    void onButtonPressed();

protected:
    void paintEvent(QPaintEvent*);
};

#endif // FONTPANEL_H
