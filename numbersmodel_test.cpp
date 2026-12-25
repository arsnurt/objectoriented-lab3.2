#include "numbersmodel.h"

#include <QDebug>

int main()
{
    int signalCount = 0;
    NumbersModel::Values seen{};
    NumbersModel model;

    QObject::connect(&model, &NumbersModel::valuesChanged, &model, [&] {
        ++signalCount;
        seen = model.values();
    });

    model.setA(95);

    if (signalCount != 1 || seen.a != 95 || seen.b != 95 || seen.c != 95) {
        qCritical() << "Expected one signal with (95, 95, 95); got"
                    << signalCount << "signal(s), last snapshot:"
                    << seen.a << seen.b << seen.c;
        return 1;
    }

    qInfo() << "Model test passed";
    return 0;
}
