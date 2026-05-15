#include "toolbutton.h"

ToolButton::ToolButton(QString type,QString toolname,QString iconname,QWidget *parent) : QToolButton{parent}
{
    this->type = type;
    this->toolName = toolname;
    this->iconName = iconname;
    keys.clear();

    this->setText(toolname);
}

void ToolButton::addKey(QString key)
{
    if (!keys.contains(key))
        keys.push_back(key);
}
