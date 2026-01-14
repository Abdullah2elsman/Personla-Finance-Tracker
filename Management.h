#ifndef MANAGEMENT_H
#define MANAGEMENT_H

#include "FileHandler.h"
#include <string>
#include <vector>
#include "Status.h"
#include "Finance.h"

using namespace std;
class Management
{
protected:
    FileHandler *file;
    vector<Finance *> records;
    virtual Finance *createFinance(double amount, const string &type, const string &date) = 0;
    int loadRecords()
    {
        vector<string> lines;
        int status = file->readLinesFile(lines);
        if (status != SUCCESS)
            return status;

        for (string line : lines)
        {
            Finance *obj;
            stringstream ss(line);
            string amountStr, type, date;
            getline(ss, amountStr, ',');
            getline(ss, type, ',');
            getline(ss, date);
            double amount = stod(amountStr);
            obj = createFinance(amount, type, date);
            records.push_back(obj);
        }
        return SUCCESS;
    }
    int saveAll()
    {
        file->createFile(); // To delete the content of file
        for (Finance *finance : records)
        {
            string record = to_string(finance->getAmount()) + "," +
                            finance->getType() + "," +
                            finance->getDate();
            file->writeToFile(record, 1);
        }
        return SUCCESS;
    }
    int searchOnTypeWithDate(string type, string date)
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
        loadRecords();
    }

    ~Management()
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
        return file->writeToFile(record, 1);
    }

    virtual int update(string oldType, string date, double newAmount, string newType)
    {
        int index = searchOnTypeWithDate(oldType, date);
        if (index == NOT_FOUND)
        {
            return NOT_FOUND;
        }

        Finance *finance = records[index];
        int status = finance->create(newAmount, oldType, date);
        if (status != SUCCESS)
        {
            return status;
        }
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
        return saveAll();
    }

    virtual int view(vector<Finance *> records)
    {
        records = this->records;
        return SUCCESS;
    }
};

#endif