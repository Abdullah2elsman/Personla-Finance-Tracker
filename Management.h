#ifndef MANAGEMENT_H
#define MANAGEMENT_H

#include "FileHandler.h"
#include <string>
#include <vector>
#include <sstream>
#include "Status.h"
#include "Finance.h"
#include <iomanip>

using namespace std;
class Management
{
protected:
    FileHandler *file;
    vector<Finance *> records;
    virtual Finance *createFinance(double amount, const string &type, const string &date) = 0;
    bool fileState;
    int loadRecords()
    {
        vector<string> lines;
        int status = file->readLinesFile(lines);
        if (status != SUCCESS)
            return status;

        for (string &line : lines)
        {
            if (!line.empty())
            {
                stringstream ss(line);
                string amountStr, type, date;

                getline(ss, amountStr, ',');
                getline(ss, type, ',');
                getline(ss, date);

                double amount = stod(amountStr);
                Finance *obj = createFinance(amount, type, date);
                records.push_back(obj);
            }
        }
        return SUCCESS;
    }

    virtual int searchOnTypeWithDate(string type, string date)
    {
        for (int i = 0; i < records.size(); i++)
        {
            if (records[i]->getType() == type && records[i]->getDate() == date)
            {
                return i;
            }
        }
        return NOT_FOUND;
    }
    Management(string fileName)
    {
        file = new FileHandler(fileName);
        if (!file->fileExists())
        {
            file->createFile();
        }
        fileState = NULL;
    }

    virtual ~Management()
    {
        for (Finance *f : records)
        {
            delete f;
        }
        delete file;
    }

public:
    virtual int add(double amount, string type, string date)
    {
        if (searchOnTypeWithDate(type, date) != NOT_FOUND)
        {
            return EXISTS;
        }

        Finance *finance = createFinance(amount, type, date);
        int status = finance->create(amount, type, date);
        if (status != SUCCESS)
        {
            delete finance;
            return status;
        }
        string record = to_string(amount) + "," + type + "," + date;
        records.push_back(finance);
        fileState = ADDED;
        return saveAll();
    }

    virtual int update(string oldType, string date, double newAmount, string newType)
    {
        int index = searchOnTypeWithDate(oldType, date);
        if (index == NOT_FOUND)
        {
            return NOT_FOUND;
        }

        int s1 = records[index]->setAmount(newAmount);
        int s2 = records[index]->setType(newType);
        int s3 = records[index]->setDate(date);

        if (s1 != SUCCESS)
            return s1;
        if (s2 != SUCCESS)
            return s2;
        if (s3 != SUCCESS)
            return s3;

        fileState = UPDATED;
        return saveAll();
    }

    virtual int deleteRecord(string type, string date)
    {
        int index = searchOnTypeWithDate(type, date);
        if (index == NOT_FOUND)
        {
            return NOT_FOUND;
        }
        delete records[index];
        records.erase(records.begin() + index);

        fileState = DELETED;
        return saveAll();
    }

    virtual int view(vector<Finance *> &records)
    {
        records = this->records;
        return SUCCESS;
    }

private:
    string formatFinanceRecord(Finance *finance)
    {
        stringstream ss;
        ss << fixed << setprecision(2) << finance->getAmount() << ","
           << finance->getType() << ","
           << finance->getDate();
        return ss.str();
    }
    int saveAll()
    {
        if (fileState >= SUCCESS)
            ;
        if (fileState == ADDED)
        {
            Finance *lastRecord = records.back();

            file->writeToFile(formatFinanceRecord(lastRecord), 1); // Append
        }
        else
        {
            file->createFile();
            for (Finance *record : records)
            {
                file->writeToFile(formatFinanceRecord(record), 1); // Append
            }
        }
        fileState = SUCCESS;
        return SUCCESS;
    }
};

#endif