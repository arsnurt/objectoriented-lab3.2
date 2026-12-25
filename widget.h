#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "numbersmodel.h"
#include <array>

class QLineEdit;
class QSpinBox;
class QSlider;

class Widget : public QWidget
{
    Q_OBJECT
    NumbersModel model_;
    struct Editors
    {
        QLineEdit* text;
        QSpinBox* spin;
        QSlider* slider;
    };

    std::array<Editors, 3> editors_{};
    void refreshFromModel();
    void applyEdit(int row, int value);
    void restoreRow(int row);
    void showRow(int row, int value);



public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget() override;
};

#endif