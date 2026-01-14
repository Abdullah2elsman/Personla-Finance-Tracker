#include "Finance.h"
#include "Income.h"
#include "vector"
#include <iostream>
using namespace std;
int main()
{
    Finance *income = new Income(5000, "test", "2025-10-02");
    Income *income2 = new Income(5000, "test", "2025-10-02");

    cout << income->test();
    cout << income2->test();
}