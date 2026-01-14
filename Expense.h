#ifndef EXPENSE_H
#define EXPENSE_H

#include "Finance.h"
class Expense : public Finance
{
public:
    Expense() : Finance() {}

    Expense(double amount, string category, string date)
    {
        create(amount, category, date);
    }

    string getCategory() { return type; }
};

#endif