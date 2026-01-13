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
            double amount = std::stod(amountStr);
            obj->create(amount, type, date);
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
        delete file;
    }

    int add()
};