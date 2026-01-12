#include "User.h"
#include "FileHandler.h"
#include <string>
class Expense
{

    double amount;
    string category;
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

    int addExpense(double amount, string category, string date)
    {
        string record = to_string(amount) + "," + category + "," + date;
        return file->writeToFile(record, 1);
    }

    int updateExpense(int index, double newAmount, string newCategory, string newDate)
    {
        vector<string> records;
        if (!file->readFromFile(records))
        {
            return -1; // Reading is fail
        }

        if (index < 0 || index >= records.size())
            return 0; // Record is not found

        records[index] = to_string(newAmount) + "," + newCategory + "," + newDate;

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

    double totalSpentByCategory(string category) {
    vector<string> records;
    double total = 0;

    if (!file->readFromFile(records)) {
        return 0; // Reading failed
    }

    for (int i = 0; i < records.size(); i++) {
        int amountPos = (int)records[i].find(',');
        int catPos = (int)records[i].find(',', amountPos + 1);

        if (amountPos != -1 && catPos != -1) {
            string cat = records[i].substr(amountPos + 1, catPos - amountPos - 1);
            
            if (cat == category) {
                string amountStr = records[i].substr(0, amountPos);
                total += stod(amountStr);
            }
        }
    }
    return total;
}

    ~Expense()
    {
        delete file;
    }
};