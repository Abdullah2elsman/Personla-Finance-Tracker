#ifndef FINANCE_H
#define FINANCE_H
#include <string>
#include <regex>
#include "Status.h"

using namespace std;
class Finance
{
protected:
    double amount;
    string type;
    string date;

    bool isValidDate(string date)
    {
        regex pattern(R"(\d{4}-\d{2}-\d{2})");
        return regex_match(date, pattern);
    }

    int status;
    Finance()
    {
        amount = 0;
        type = "";
        date = "";
    }

public:
    int create(double amount, string type, string date)
    {
        int status;
        status = setType(type);
        if (status != SUCCESS)
            return status;

        status = setDate(date);
        if (status != SUCCESS)
            return status;

        status = setAmount(amount);
        if (status != SUCCESS)
            return status;
        return SUCCESS;
    }
    ~Finance() {}

    // ===== Amount =====
    int setAmount(double amount)
    {
        if (amount < 10 || amount > 100000)
        {
            return INVALID_AMOUNT;
        }
        this->amount = amount;
        return SUCCESS;
    }

    double getAmount()
    {
        return amount;
    }
    // ===== Type =====
    int setType(string type)
    {
        if (type.empty())
            return INVALID_TYPE;

        this->type = type;
        return SUCCESS;
    }

    string getType()
    {
        return type;
    }

    // ===== Date =====
    int setDate(string date)
    {
        if (!isValidDate(date))
            return INVALID_DATE;

        this->date = date;
        return SUCCESS;
    }

    string getDate()
    {
        return date;
    }

    virtual string toString(){
        cout << amount << "\t" << type << "\t" << date;
    }
};

#endif