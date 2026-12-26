#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H
#pragma once
#include <algorithm>
#include <QObject>
#include <QSettings>
#include <QVariant>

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
    bool setA(int value)
    {
        if (value < 0 || value > 100) {
            return false;
        }

        const int nextB = std::max(values_.b, value);
        const int nextC = std::max(values_.c, nextB);

        return commit(Values{value, nextB, nextC});
    }

    bool setB(int value)
    {
        if (value < 0 || value > 100) {
            return false;
        }

        return commit(Values{values_.a, std::clamp(value, values_.a, values_.c), values_.c});
    }

    bool setC(int value)
    {
        if (value < 0 || value > 100) {
            return false;
        }

        const int nextB = std::min(values_.b, value);
        const int nextA = std::min(values_.a, nextB);

        return commit(Values{nextA, nextB, value});
    }

    void start()
    {
        if (persistenceEnabled_) {
            return;
        }

        loadStoredValues();
        persistenceEnabled_ = true;
        emit valuesChanged();
    }

    ~NumbersModel() override
    {
        if (!persistenceEnabled_) {
            return;
        }

        QSettings settings(QStringLiteral("OOPLabs"), QStringLiteral("Lab3_2"));
        settings.setValue(QStringLiteral("triple"),
                          QVariantList{values_.a, values_.b, values_.c});
        settings.sync();
    }

signals:
    void valuesChanged();

private:
    Values values_{10, 50, 90};
    bool persistenceEnabled_ = false;

    bool commit(Values next)
    {
        if (next.a == values_.a &&
            next.b == values_.b &&
            next.c == values_.c) {
            return false;
        }

        values_ = next;
        emit valuesChanged();
        return true;
    }
    void loadStoredValues()
    {
        QSettings settings(QStringLiteral("OOPLabs"), QStringLiteral("Lab3_2"));
        const auto stored = settings.value(QStringLiteral("triple")).toList();

        if (stored.size() != 3) {
            return;
        }

        bool okA = false, okB = false, okC = false;
        const Values loaded{
            stored.at(0).toInt(&okA),
            stored.at(1).toInt(&okB),
            stored.at(2).toInt(&okC)
        };

        const bool ordered = 0 <= loaded.a && loaded.a <= loaded.b
                             && loaded.b <= loaded.c && loaded.c <= 100;

        if (okA && okB && okC && ordered) {
            values_ = loaded;
        }
    }


};

#endif // NUMBERSMODEL_H
