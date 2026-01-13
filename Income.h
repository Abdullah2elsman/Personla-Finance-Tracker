#include "Finance.h"
class Income : private Finance
{
public:
    Income() {}

    Income(double amount, string source, string date)
    {
        status = create(amount, source, date);
    }

    string getSource(){
        return type;
    }

    double getAmount(){
        return amount;
    }

    string getDate(){
        return date;
    }
};
