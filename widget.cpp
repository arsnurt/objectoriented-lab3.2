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

    connect(&model_, &NumbersModel::valuesChanged,
            this, &Widget::refreshFromModel);

    layout->addWidget(new QLabel(labels[row], this), row, 0);
    layout->addWidget(editors.text, row, 1);
    layout->addWidget(editors.spin, row, 2);
    layout->addWidget(editors.slider, row, 3);
}
}

void Widget::refreshFromModel()
{
    const auto values = model_.values();
    const int numbers[] = {values.a, values.b, values.c};

    for (int row = 0; row < 3; ++row) {
        const auto& editors = editors_[row];
        const QSignalBlocker blockText(editors.text);
        const QSignalBlocker blockSpin(editors.spin);
        const QSignalBlocker blockSlider(editors.slider);

        editors.text->setText(QString::number(numbers[row]));
        editors.spin->setValue(numbers[row]);
        editors.slider->setValue(numbers[row]);
    }
}

Widget::~Widget() = default;
