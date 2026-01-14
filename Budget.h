#ifndef BUDGET_H
#define BUDGET_H

#include "Finance.h"
class Budget : public Finance
{
public:
    Budget() : Finance() {}

    Budget(double amount, string category, string date)
    {
        create(amount, category, date);
    }

    string getCategory() { return type; }
};

#endif