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

        values_ = Values{value, nextB, nextC};
    }


private:
    Values values_{10, 50, 90};
};

#endif // NUMBERSMODEL_H
