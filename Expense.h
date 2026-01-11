#include "User.h"
#include "FileHandler.h"
#include <string>
class Expense
{

    User *user;
    double amount;
    string source;
    string date;
    FileHandler *file;

public:
    Expense()
    {
        file = new FileHandler("Expense.txt");

        if (!file->fileExists())
        {
            file->createFile();
        }
    }

    int addExpense(double amount, string source, string date)
    {
        string record = to_string(amount) + "," + source + "," + date;
        return file->writeToFile(record, 1);
    }

    int updateExpense(int index, double newAmount, string newSource, string newDate)
    {
        vector<string> records;
        if (!file->readFromFile(records))
        {
            return -1; // Reading is fail
        }

        if (index < 0 || index >= records.size())
            return 0; // Record is not found

        records[index] = to_string(newAmount) + "," + newSource + "," + newDate;

        file->createFile(); // To delete the content of file
        for (int i = 0; i < records.size(); i++)
        {
            file->writeToFile(records[i], 1);
        }
        return 1; // Success Updated
    }

    int deleteExpense(int index)
    {
        vector<string> records;

        if(!file->readFromFile(records)){
            return -1; // Reading is fail
        }

        if(index < 0 || index >= records.size()){
            return 0; // Record in not found
        }

        records.erase(records.begin() + index);

        file->createFile(); // Delete the content of file

        for(int i = 0; i < records.size(); i++){
            file->writeToFile(records[i],1);
        }
        return 1; // Success Deleted

    }

    int viewExpense(vector<string> &records)
    {
        if(!file->readFromFile(records)){
            return 0; // Reading is fail
        }

        return 1; // Success View
    }

    ~Expense()
    {
        delete file;
    }
};