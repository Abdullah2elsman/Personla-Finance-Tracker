#ifndef BUDGET_H
#define BUDGET_H

#include "FileHandler.h"

class Budget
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
    Budget()
    {
        file = new FileHandler("Budget.txt");
        if (!file->fileExists())
        {
            file->createFile();
        }
        file->readLinesFile(records);
    }
    ~Budget()
    {
        delete file;
    }

    int setBudget(string category, double limit)
    {
        if (limit < 0 || limit > 100000)
        {
            return -1; // Invalid Limit
        }

        int index = searchOnCategory(category);

        if (index != -1)
        {
            records[index] = category + "," + to_string(limit);
            return saveAll();
        }
        else
        {
            string record = category + "," + to_string(limit);
            records.push_back(record);
            return file->writeToFile(record, 1);
        }
        return 1;
    }

    int viewBudgets(vector<string> &records)
    {
        records = this->records;
        return 1;
    }

    double getLimitForCategory(string category)
    {
        int index = searchOnCategory(category);
        if (index == -1)
        {
            return 0.0; // Category not found
        }
        string record = records[index];
        int firstComma = record.find(',');
        double limit = stod(record.substr(firstComma + 1));
        return limit;
    }
};

#endif