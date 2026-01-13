#include "User.h"
#include "FileHandler.h"
#include <string>
class IncomeManagement
{
private:
    double amount;
    string source;
    string date;
    FileHandler *file;
    vector<string> records;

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

    int searchOnSource(string source)
    {
        for (int i = 0; i < records.size(); i++)
        {
            string record = records[i];
            int firstComma = record.find(',');
            int lastComma = record.rfind(',');
            string recordSource = record.substr(firstComma + 1, lastComma - firstComma - 1);

            if (recordSource == source)
            {
                return i;
            }
        }
        return -1; // Source not found
    }

    int saveAll()
    {
        file->createFile(); // To delete the content of file
        for (int i = 0; i < records.size(); i++)
        {
            file->writeToFile(records[i], 1);
        }
        return 1; // Success Saved
    }

public:
    IncomeManagement()
    {
        file = new FileHandler("Income.txt");

        if (!file->fileExists())
        {
            file->createFile();
        }
        file->readFromFile(records);
    }
    ~IncomeManagement()
    {
        delete file;
    }

    int addIncome(double amount, string source, string date)
    {
        if (!setAmount(amount))
        {
            return -1; // Invalid Amount
        }
        if (searchOnSource(source) != -1)
        {
            return -2; // Source is already exist
        }
        string record = to_string(amount) + "," + source + "," + date;
        records.push_back(record);
        return file->writeToFile(record, 1);
    }

    int updateIncome(string oldSource, double newAmount, string newSource, string newDate)
    {
        int index = searchOnSource(oldSource);
        if (index == -1)
        {
            return 0; // Record is not found
        }

        records[index] = to_string(newAmount) + "," + newSource + "," + newDate;

        return saveAll(); // Success Updated
    }

    int deleteIncome(string oldSource)
    {
        int index = searchOnSource(oldSource);
        if (index == -1)
        {
            return 0; // Record in not found
        }

        records.erase(records.begin() + index);

        return saveAll(); // Success Deleted
    }

    int viewIncomes(vector<string> &records)
    {
        records = this->records;
        return 1; // Success View
    }
};