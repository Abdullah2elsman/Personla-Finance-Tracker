#include "User.h"
#include "FileHandler.h"
#include "Expense.h"
#include <string>
#include <vector>


class ExpenseManagement
{
private:
    FileHandler *file;
    
    vector<Expense> records;

private:

int setAmount(double amount)
    {
        if (amount >= 10 && amount <= 5000000)
        {
            this->amount = amount;
            return 1;
        }

        return 0;
    }
    void loadRecords()
    {
        records.clear();
        file->readFromFile(records);
    }

    int searchOnCategory(string category)
    {
        for (int i = 0; i < records.size(); i++)
        {
            string record = records[i];
            int firstComma = record.find(',');
            string recordCategory = record.substr(0, firstComma);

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
    Expense()
    {
        file = new FileHandler("Expense.txt");
        if (!file->fileExists())
        {
            file->createFile();
        }
        loadRecords();
    }

    ~Expense()
    {
        delete file;
    }

    int addExpense(double amount, string category, string date)
    {
        string record = to_string(amount) + "," + category + "," + date;
        records.push_back(record);
        return file->writeToFile(record, 1);
    }

    int updateExpense(string oldCategory, double newAmount, string newCategory, string newDate)
    {
        int index = searchOnCategory(oldCategory);
        if (index == -1)
        {
            return 0; // Record is not found
        }

        records[index] = to_string(newAmount) + "," + newCategory + "," + newDate;
        return saveAll();
    }

    int deleteExpense(int index)
    {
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
            size_t amountPos = records[i].find(',');
            size_t catPos = records[i].find(',', amountPos + 1);

            if (amountPos != string::npos && catPos != string::npos)
            {
                string cat = records[i].substr(amountPos + 1, catPos - amountPos - 1);

                if (cat == category)
                {
                    string amountStr = records[i].substr(0, amountPos);
                    total += stod(amountStr);
                }
            }
        }
        return total;
    }
};