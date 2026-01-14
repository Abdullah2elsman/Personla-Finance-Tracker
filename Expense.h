#ifndef EXPENSE_H
#define EXPENSE_H

#include "Finance.h"
class Expense : public Finance
{
public:
    Expense() {}

    Expense(double amount, string category, string date)
    {
        status = create(amount, category, date);
    }

    string getCategory()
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
};

#endif
