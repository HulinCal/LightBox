#ifndef TOOLBUTTON_H
#define TOOLBUTTON_H

#include <QToolButton>
#include <QObject>
#include <QStringList>

class ToolButton : public QToolButton
{
    Q_OBJECT
public:
    /**
     * @param type:video或者photo
     * @param name:工具名，唯一的，不能为空
     * @param iconname:icon文件名
     */
    explicit ToolButton(QString type,QString toolname,QString iconname = QString(),QWidget *parent = nullptr);

    //工具类型--暂时只有两类：video:视频工具 / photo:图片工具
    QString type;

    //工具名，唯一的
    QString toolName;

    //icon文件名
    QString iconName;

    //关键字，用来搜索工具按钮
    QStringList keys;

    void addKey(QString);
};

#endif // TOOLBUTTON_H
