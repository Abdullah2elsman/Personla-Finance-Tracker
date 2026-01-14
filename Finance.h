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
        if (!regex_match(date, pattern))
            return false;

        int year, month, day;
        char dash1, dash2;
        stringstream ss(date);
        ss >> year >> dash1 >> month >> dash2 >> day;

        if (month < 1 || month > 12)
            return false;

        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        {
            daysInMonth[1] = 29;
        }

        if (day < 1 || day > daysInMonth[month - 1])
            return false;

        if (year < 2000 || year > 2100)
            return false;

        return true;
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
    virtual ~Finance() {}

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

    double getAmount() { return amount; }
    // ===== Type =====
    int setType(string type)
    {
        if (type.empty())
            return INVALID_TYPE;

        this->type = type;
        return SUCCESS;
    }

    string getType() { return type; }

    // ===== Date =====
    int setDate(string date)
    {
        if (!isValidDate(date))
            return INVALID_DATE;

        this->date = date;
        return SUCCESS;
    }

    string getDate() { return date; }
};

#endif