#include "Budget.h"
#include "Management.h"
class BudgetManagement: public Management
{
public:
    BudgetManagement() : Management("Budget.txt")
    {
        loadRecords();
    }
protected:
    Finance *createFinance(double amount, const string &type, const string &date)
    {
        Budget *budget = new Budget(amount, type, date);
        return budget;
    }

public:
    int searchOnTypeWithDate(string category, string date) override
    {
        string monthToSearch = date.substr(0, 7); 

        for (int i = 0; i < records.size(); i++)
        {
            string recordMonth = records[i]->getDate().substr(0, 7);
            
            if (records[i]->getType() == category && recordMonth == monthToSearch)
            {
                return i;
            }
        }
        return NOT_FOUND;
    }

    double getBudgetLimit(string category, string date)
    {
        
        int index = searchOnTypeWithDate(category, date);
        
        if (index == NOT_FOUND)
        {
            return 0.0; 
        }
        
        return records[index]->getAmount();
    }

};