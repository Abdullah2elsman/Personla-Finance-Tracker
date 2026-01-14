#include "Management.h"
#include "Income.h"

class IncomeManagement : public Management
{
public:
    IncomeManagement() : Management("Income.txt") {}

protected:
    Finance *createFinance(double amount, const string &source, const string &date) 
    {
        Income *income = new Income();
        income->create(amount, source, date);
        return income;
    }

public:

    double getTotalIncomeBySource(string source)
    {
        double total = 0;
        for (Finance *income : records)
        {
            
            if (income->getType() == source)
            {
                total += income->getAmount();
            }
        }
        return total;
    }


};