#ifndef INCOME_H
#define INCOME_H

#include "Finance.h"
class Income : public Finance
{
public:
    Income() : Finance() {}

    Income(double amount, string source, string date)
    {
        create(amount, source, date);
    }

    string getSource() { return type; }
};

#endif