#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H
#pragma once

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

private:
    Values values_{10, 50, 90};
};

#endif // NUMBERSMODEL_H
