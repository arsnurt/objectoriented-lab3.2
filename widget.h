#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "numbersmodel.h"

class Widget : public QWidget
{
    Q_OBJECT
    NumbersModel model_;
public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;
};

#endif