#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H
#pragma once
#include <algorithm>
class NumbersModel
{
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

private:
    Values values_{10, 50, 90};

    void commit(Values next)
    {
        values_ = next;
    }

};

#endif // NUMBERSMODEL_H
