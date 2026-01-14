#include "Management.h"
#include "Income.h"

class IncomeManagement : public Management
{
public:
    IncomeManagement() : Management("Income.txt")
    {
        loadRecords();
    }

protected:
    Finance *createFinance(double amount, const string &source, const string &date)
    {
        Income *income = new Income(amount, source, date);
        return income;
    }

public:
    double getTotalIncomeBySource(string source)
    {
        double total = 0;
        for (Finance *record : records)
        {

            if (record->getType() == source)
            {
                total += record->getAmount();
            }
        }
        return total;
    }

    double getTotalIncome()
    {
        double total = 0;
        for (Finance *record : records)
        {
            total += record->getAmount();
        }
        return total;
    }
};