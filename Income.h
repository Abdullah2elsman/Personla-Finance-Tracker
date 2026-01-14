#ifndef INCOME_H
#define INCOME_H

#include "Finance.h"
class Income : public Finance
{
public:
    Income() {}

    Income(double amount, string source, string date)
    {
        create(amount, source, date);
    }

    string getSource()
    {
        return type;
    }

    double getAmount()
    {
        return amount;
    }

    string getDate()
    {
        return date;
    }

    string test()
    {
        return "test";
    }
};

#endif
