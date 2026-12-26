#include "widget.h"
#include "widget.h"

#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSlider>
#include <QSpinBox>
#include <QSignalBlocker>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    auto* layout = new QGridLayout(this);
    const QString labels[] = {
        QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")
};

for (int row = 0; row < 3; ++row) {
    auto& editors = editors_[row];
    editors.text = new QLineEdit(this);
    editors.spin = new QSpinBox(this);
    editors.slider = new QSlider(Qt::Horizontal, this);

    editors.spin->setRange(0, 100);
    editors.slider->setRange(0, 100);

    layout->addWidget(new QLabel(labels[row], this), row, 0);
    layout->addWidget(editors.text, row, 1);
    layout->addWidget(editors.spin, row, 2);
    layout->addWidget(editors.slider, row, 3);

    const auto submit = [this, row](int value) {
        applyEdit(row, value);
    };

    connect(editors.spin, &QSpinBox::valueChanged, this, submit);
    connect(editors.slider, &QSlider::valueChanged, this, submit);
    connect(editors.text, &QLineEdit::editingFinished, this, [this, row] {
        bool ok = false;
        const int value = editors_[row].text->text().toInt(&ok);

        if (!ok) {
            restoreRow(row);
            return;
        }

        applyEdit(row, value);
    });


}
    connect(&model_, &NumbersModel::valuesChanged,
            this, &Widget::refreshFromModel);
    model_.start();
}

void Widget::refreshFromModel()
{
    const auto values = model_.values();
    showRow(0, values.a);
    showRow(1, values.b);
    showRow(2, values.c);
}

void Widget::restoreRow(int row)
{
    const auto values = model_.values();
    const int numbers[] = {values.a, values.b, values.c};
    showRow(row, numbers[row]);
}

void Widget::showRow(int row, int value)
{
    const auto& editors = editors_[row];
    const QSignalBlocker blockText(editors.text);
    const QSignalBlocker blockSpin(editors.spin);
    const QSignalBlocker blockSlider(editors.slider);

    editors.text->setText(QString::number(value));
    editors.spin->setValue(value);
    editors.slider->setValue(value);
}

void Widget::applyEdit(int row, int value)
{
    bool changed;
    switch (row) {
    case 0: changed = model_.setA(value); break;
    case 1: changed = model_.setB(value); break;
    case 2: changed = model_.setC(value); break;
    default: return;
    }

    if (!changed) {
        restoreRow(row);
    }
}

Widget::~Widget() = default;
