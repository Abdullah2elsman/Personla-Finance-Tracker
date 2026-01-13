#include "FileHandler.h"
#include <string>
#include <vector>
#include "Expense.h"
#include "Status.h"

class ExpenseManagement
{
private:
    FileHandler *file;
    vector<Expense *> records;

private:
    int loadRecords()
    {
        vector<string> lines;
        int status = file->readLinesFile(lines);

        if (status != SUCCESS)
            return status;

        for (string &line : lines)
        {
            stringstream ss(line);

            string amountStr, category, date;

            getline(ss, amountStr, ',');
            getline(ss, category, ',');
            getline(ss, date);

            double amount = stod(amountStr);

            Expense *expense = new Expense(amount, category, date);

            records.push_back(expense);
        }
        return SUCCESS;
    }
    int searchOnCategoryWithDate(string category, string date)
    {
        for (int i = 0; i < records.size(); i++)
        {
            if (records[i]->getCategory() == category && records[i]->getDate() == date)
            {
                return i;
            }
        }
        return NOT_FOUND;
    }

    int saveAll()
    {
        file->createFile(); // To delete the content of file
        for (Expense *expense : records)
        {
            string record = to_string(expense->getAmount()) + "," +
                            expense->getCategory() + "," +
                            expense->getDate();
            file->writeToFile(record, 1);
        }
        return SUCCESS;
    }

public:
    ExpenseManagement()
    {
        file = new FileHandler("Expense.txt");
        if (!file->fileExists())
        {
            file->createFile();
        }
        loadRecords();
    }

    ~ExpenseManagement()
    {
        for (Expense *e : records)
        {
            delete e;
        }
        delete file;
    }

    int addExpense(double amount, string category, string date)
    {
        if (searchOnCategoryWithDate(category, date) != NOT_FOUND)
        {
            return Exists;
        }
        Expense *expense = new Expense();
        int status = expense->create(amount, category, date);
        if (status != SUCCESS)
        {
            delete expense;
            return status;
        }
        string record = to_string(amount) + "," + category + "," + date;
        records.push_back(expense);
        return file->writeToFile(record, 1);
    }

    int updateExpense(string oldCategory, string date, double newAmount, string newCategory)
    {
        int index = searchOnCategoryWithDate(oldCategory, date);
        if (index == NOT_FOUND)
        {
            return NOT_FOUND;
        }

        Expense *expense = records[index];
        int status = expense->create(newAmount, newCategory, date);
        if (status != SUCCESS)
        {
            return status;
        }
        return saveAll();
    }

    int deleteExpense(string category, string date)
    {
        int index = searchOnCategoryWithDate(category, date);
        if (index == NOT_FOUND)
        {
            return NOT_FOUND;
        }
        delete records[index];
        records.erase(records.begin() + index);
        return saveAll();
    }

    int viewExpenses(vector<Expense *> &records)
    {
        records = this->records;
        return SUCCESS;
    }

    double getTotalSpentByCategory(string category)
    {
        double total = 0;

        for (Expense *expense : records)
        {
            if (expense->getCategory() == category)
            {
                total += expense->getAmount();
            }
        }

        return total;
    }
};