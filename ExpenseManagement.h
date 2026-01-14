#include "Management.h"
#include "Expense.h"

class ExpenseManagement : public Management
{
public:
    ExpenseManagement() : Management("Expense.txt")
    {
        loadRecords();
    }

protected:
    Finance *createFinance(double amount, const string &type, const string &date)
    {
        Expense *expense = new Expense(amount, type, date);
        return expense;
    }

public:
    double getTotalSpentByCategory(string category)
    {
        double total = 0;

        for (Finance *expense : records)
        {
            if (expense->getType() == category)
            {
                total += expense->getAmount();
            }
        }

        return total;
    }

    double getTotalExpenses()
    {
        double total = 0;
        for (Finance *record : records)
        {
            total += record->getAmount();
        }
        return total;
    }
};