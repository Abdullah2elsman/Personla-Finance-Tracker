#include "FileHandler.h"
#include <string>
#include <vector>

class ExpenseManagement
{
private:
    FileHandler *file;

    vector<string> records;

private:
    int searchOnCategory(string category)
    {
        for (int i = 0; i < records.size(); i++)
        {
            string record = records[i];
            int firstComma = record.find(',');
            int lastComma = record.rfind(',');
            string recordCategory = record.substr(firstComma + 1, lastComma - firstComma - 1);

            if (recordCategory == category)
            {
                return i;
            }
        }
        return -1; // Category not found
    }

    int saveAll()
    {
        file->createFile(); // To delete the content of file
        for (string record : records)
        {
            file->writeToFile(record, 1);
        }
        return 1;
    }

public:
    ExpenseManagement()
    {
        file = new FileHandler("Expense.txt");
        if (!file->fileExists())
        {
            file->createFile();
        }
        file->readFromFile(records);
    }

    ~ExpenseManagement()
    {
        delete file;
    }

    int addExpense(double amount, string category, string date)
    {
        if (amount < 0 || amount > 100000)
        {
            return -1; // Invalid Amount
        }

        // int index = searchOnCategory(category);
        // if (index != -1)
        // {
        //     return -2; // Category is not exists
        // }
        string record = to_string(amount) + "," + category + "," + date;
        records.push_back(record);
        return file->writeToFile(record, 1);
    }

    int updateExpense(string oldCategory, double newAmount, string newCategory, string newDate)
    {
        if (newAmount < 10 || newAmount > 100000)
        {
            return -1; // Invalid Amount
        }
        int index = searchOnCategory(oldCategory);
        if (index == -1)
        {
            return 0; // Record is not found
        }

        records[index] = to_string(newAmount) + "," + newCategory + "," + newDate;
        return saveAll();
    }

    int deleteExpense(string category)
    {
        int index = searchOnCategory(category);
        if (index == -1)
        {
            return 0; // Record is not found
        }

        records.erase(records.begin() + index);
        return saveAll();
    }

    int viewExpenses(vector<string> &records)
    {
        records = this->records;
        return 1;
    }

    double getTotalSpentByCategory(string category)
    {
        double total = 0;

        for (int i = 0; i < records.size(); i++)
        {
            string record = records[i];

            int firstComma = record.find(',');
            int lastComma = record.rfind(',');
            string recordCategory = record.substr(firstComma + 1, lastComma - firstComma - 1);

            if (recordCategory == category)
            {
                double amount = stod(record.substr(0, firstComma));
                total += amount;
            }
        }

        return total;
    }
};