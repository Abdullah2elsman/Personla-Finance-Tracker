#include "FileHandler.h"

class Budget
{
private:
    FileHandler *file;

public:
    Budget()
    {
        file = new FileHandler("Budget.txt");
        if (!file->fileExists())
        {
            file->createFile();
        }
    }

    int setBudget(string category, double limit)
    {
        vector<string> records;
        file->readFromFile(records);

        int index = findCategoryIndex(category, records);

        if (index != -1)
        {

            records[index] = category + "," + to_string(limit);

            file->createFile();
            for (int i = 0; i < records.size(); i++)
            {
                file->writeToFile(records[i], 1);
            }
            return 2; // Updated
        }
        else
        {
            string record = category + "," + to_string(limit);
            return file->writeToFile(record, 1); // Added
        }
    }

    double getLimitForCategory(string category)
    {
        vector<string> records;
        if (!file->readFromFile(records))
        {
            return -1; // Reading is fail
        }

        int index = findCategoryIndex(category, records);
        if (index != -1)
        {
            int pos = (int)records[index].find(',');
            string price = records[index].substr(pos + 1);
            if (!price.empty())
            {
                return stod(price);
            }
        }
        return 0; // Category not found
    }

    int viewBudgets(vector<string> &records)
    {
        if (!file->readFromFile(records))
        {
            return 0;
        }
        return 1;
    }

private:
    int findCategoryIndex(string category, const vector<string> &records)
    {
        for (int i = 0; i < records.size(); i++)
        {
            int pos = (int)records[i].find(',');
            if (pos != -1)
            {
                if (records[i].substr(0, pos) == category)
                {
                    return i; // Found
                }
            }
        }
        return -1; // Not found
    }

    ~Budget()
    {
        delete file;
    }
};