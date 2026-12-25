#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H
#pragma once
#include <algorithm>
#include <QObject>
class NumbersModel : public QObject
{
    Q_OBJECT

public:

    struct Values
    {
        int a;
        int b;
        int c;
    };

    Values values() const
    {
        return values_;
    }
    void setA(int value)
    {
        if (value < 0 || value > 100) {
            return;
        }

        const int nextB = std::max(values_.b, value);
        const int nextC = std::max(values_.c, nextB);

        commit(Values{value, nextB, nextC});
    }

    void setB(int value)
    {
        if (value < 0 || value > 100) {
            return;
        }

        commit(Values{values_.a, std::clamp(value, values_.a, values_.c), values_.c});
    }

    void setC(int value)
    {
        if (value < 0 || value > 100) {
            return;
        }

        const int nextB = std::min(values_.b, value);
        const int nextA = std::min(values_.a, nextB);

        commit(Values{nextA, nextB, value});
    }

signals:
    void valuesChanged();

private:
    Values values_{10, 50, 90};

    void commit(Values next)
    {
        if (next.a == values_.a &&
            next.b == values_.b &&
            next.c == values_.c) {
            return;
        }

        values_ = next;
        emit valuesChanged();
    }


};

#endif // NUMBERSMODEL_H
