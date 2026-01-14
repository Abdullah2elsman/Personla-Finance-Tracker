#include <iostream>
#include <vector>
#include <string>
#include "Income.h"
#include "Expense.h"
#include "IncomeManagement.h"
#include "ExpenseManagement.h"
#include "Budget.h"
#include "Notification.h"
#include "Status.h"
using namespace std;

void showWelcomeMessage()
{
    cout << "============= Personal Finance Tracker Application =============" << endl;
    cout << "Hello User! Welcome to Personal Finance Tracker Application." << endl;
    cout << "This is your first time using the application." << endl;
    cout << "this is you name: Guest, username: root, password: 123 \n\
         Use the username to login to the application."
         << endl;
}

void handleIncome(IncomeManagement &income)
{
    int selection;
    cout << "\n1. Add Income\n2. Update Incomes\n3. View Incomes \n4. Delete Income\nChoice: ";
    cin >> selection;
    if (selection == 1)
    {
        double amount;
        string source, date;
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Source: ";
        cin >> source;
        cout << "Enter Date: ";
        cin >> date;
        int status = income.add(amount, source, date);
        if (status == INVALID_AMOUNT)
        {
            cout << "Invalid Amount. Please enter an amount between 10 and 5000000." << endl;
        }
        else if (status == 0)
        {
            cout << "Failed to add income record." << endl;
        }
        else if (status == EXISTS)
        {
            cout << "Income source already exists or Empty. Please use a different source or update it." << endl;
        }
        else
        {
            cout << "Income record added successfully." << endl;
        }
    }
    else if (selection == 2)
    {
        string oldSource, newSource, date;
        double newAmount;
        cout << "Enter the source to Update: ";
        cin >> oldSource;
        cout << "Enter Date: ";
        cin >> date;
        cout << "Enter New Amount: ";
        cin >> newAmount;
        cout << "Enter New Date: ";
        cin >> newSource;
        int status = income.update(oldSource, date, newAmount, newSource);
        if (status == -1)
        {
            cout << "Invalid Amount. Please enter an amount between 10 and 5000000." << endl;
        }
        else if (status == NOT_FOUND)
        {
            cout << "Record not found." << endl;
        }
        else
        {
            cout << "Income record updated successfully." << endl;
        }
    }
    else if (selection == 3)
    {
        vector<Finance *> incomes;
        income.view(incomes);
        for (Finance *income : incomes)
            cout << income->toString() << endl;
    }
    else if (selection == 4)
    {
        string oldSource, date;
        cout << "Enter the source to Delete: ";
        cin >> oldSource;
        cout << "Enter the date of source: ";
        int status = income.deleteRecord(oldSource, date);
        if (status == NOT_FOUND)
        {
            cout << "Record not found." << endl;
        }
        else
        {
            cout << "Income record deleted successfully." << endl;
        }
    }
}

void handleExpense(ExpenseManagement &expense, Budget &budget, Notification &note)
{
    int selection;
    cout << "\n--- Expense Management ---\n";
    cout << "1. Add Expense\n2. Update Expense\n3. View Expenses\n4. Delete Expense\nChoice: ";
    cin >> selection;

    if (selection == 1)
    {
        double amount;
        string cat, date;
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Category: ";
        cin >> cat;
        cout << "Enter Date: ";
        cin >> date;

        double limit = budget.getLimitForCategory(cat);
        if (limit <= 0)
        {
            cout << "Notice: No budget limit set for this category yet." << endl;
        }

        int status = expense.add(amount, cat, date);
        if (status == -1)
        {
            cout << "Error: Invalid Amount (Must be between 10 and 50,000)." << endl;
            return;
        }

        cout << "Expense added successfully." << endl;

        if (limit > 0)
        {
            double totalSpent = expense.getTotalSpentByCategory(cat);
            int alertStatus = note.getBudgetAlertLevel(totalSpent, limit);

            if (alertStatus == 2)
            {
                cout << "\a!!! ALERT: Budget Exceeded for " << cat << " (" << totalSpent << "/" << limit << ") !!!" << endl;
            }
            else if (alertStatus == 1)
            {
                cout << "!!! WARNING: You have reached the warning threshold for " << cat << " !!!" << endl;
            }
        }
    }
    else if (selection == 2)
    {
        string oldCat, newCat, date;
        double newAmount;
        cout << "Enter the category to Update: ";
        cin >> oldCat;
        cout << "Enter Date of Transaction: ";
        cin >> date;
        cout << "Enter New Amount: ";
        cin >> newAmount;
        cout << "Enter New Category: ";
        cin >> newCat;
        int status = expense.update(oldCat, date, newAmount, newCat);
        if (status == 0)
        {
            cout << "Category not found." << endl;
        }
        else if (status == -1)
        {
            cout << "Invalid Amount. Please enter an amount between 10 and 100000." << endl;
        }
        else
        {
            cout << "Expense Category (" << oldCat << ") updated successfully to (" << newCat << ")." << endl;
        }
    }
    else if (selection == 3)
    {
        // vector<string> r;
        // expense.view(r);
        // for (auto s : r)
        //     cout << s << endl;
    }
    else if (selection == 4)
    {
        string cat, date;
        cout << "Enter the category to Delete: ";
        cin >> cat;
        cout << "Enter the date of Transaction: ";
        cin >> date;
        int status = expense.deleteRecord(cat, date);
        if (status == 0)
        {
            cout << "Category not found." << endl;
        }
        else
        {
            cout << "Expense Category (" << cat << ") deleted successfully." << endl;
        }
    }
}

void handleBudget(Budget &bud)
{
    int selection;
    cout << "\n1. Set Budget\n2. View Budgets\nChoice: ";
    cin >> selection;
    if (selection == 1)
    {
        string cat;
        double limit;
        cout << "Enter Category: ";
        cin >> cat;
        cout << "Enter Limit: ";
        cin >> limit;
        bud.setBudget(cat, limit);
        cout << "Budget Processed Successfully." << endl;
    }

    if (selection == 2)
    {
        vector<string> records;
        bud.viewBudgets(records);
        for (string record : records)
            cout << record << endl;
        return;
    }
}

// void generateReport(Income &inc, Expense &exp)
// {
//     double totalI = inc.getTotalIncome();
//     double totalE = exp.getTotalExpenses();
//     cout << "\n========== FINANCIAL REPORT (FR9) ==========" << endl;
//     cout << "Total Income:   " << totalI << endl;
//     cout << "Total Expenses: " << totalE << endl;
//     cout << "Net Balance:    " << (totalI - totalE) << endl;
//     cout << "============================================" << endl;
// }

int main()
{
    showWelcomeMessage();

    IncomeManagement income;
    ExpenseManagement expense;
    Budget budget;
    Notification note;

    int choice;
    while (choice != 5)
    {
        cout << "\n1. Income | 2. Expense | 3. Budget | 4. Report | 5. Exit\nSelection: ";
        cin >> choice;

        if (choice == 1)
        {
            handleIncome(income);
        }
        else if (choice == 2)
        {
            handleExpense(expense, budget, note);
        }
        else if (choice == 3)
        {
            handleBudget(budget);
        }
        else if (choice == 4)
        {
            // generateReport(income, expense);
        }
        else
        {
            cout << "Invalid Selection.";
        }
    }

    // Hold this feature now

    return 0;
}