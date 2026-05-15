/**
 * 图片工具按钮，需要加入到ToolNavigationPanel中
 */

#ifndef PHOTOTOOLNAVIGATION_H
#define PHOTOTOOLNAVIGATION_H

#include <QDebug>
#include <QList>
#include <QPaintEvent>
#include <QWidget>

#include <toolbutton.h>

class PhotoToolNavigation : public QWidget
{
    Q_OBJECT
public:
    explicit PhotoToolNavigation(QWidget *parent = nullptr);

    ToolButton              *removePhotoWaterMarkButton;//去水印按钮

    QList<ToolButton*> buttons;
signals:
    void pageChanged(QString);

public slots:
    void onButtonClicked();

protected:
    void paintEvent(QPaintEvent*);
};

#endif // PHOTOTOOLNAVIGATION_H
