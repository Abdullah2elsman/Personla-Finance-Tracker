#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

// Managements
#include "IncomeManagement.h"
#include "ExpenseManagement.h"
#include "BudgetManagement.h"

// Notification and Status
#include "Notification.h"
#include "Status.h"

// Reports
#include "Report.h"

// Colors of lines in console

#define RESET "\033[0m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#define RED "\033[31m"

using namespace std;

void printStatusMessage(int status, string action)
{
    if (status > 0)
    {
        cout << GREEN << "Success: " << action << " completed." << RESET << endl;
        return;
    }

    switch (status)
    {
    case INVALID_DATE:
        cout << RED << " Error: Invalid Date format (YYYY-MM-DD)." << RESET << endl;
        break;
    case INVALID_AMOUNT:
        cout << RED << " Error: Invalid Amount (Must be between 10 and 100,000)." << RESET << endl;
        break;
    case EXISTS:
        cout << YELLOW << "Notice: Record already exists." << RESET << endl;
        break;
    case NOT_FOUND:
        cout << RED << "Error: Record not found." << RESET << endl;
        break;
    default:
        cout << RED << "Unexpected error occurred (Code: " << status << ")." << RESET << endl;
    }
}

void handleManagement(Management &manager, string title)
{
    int selection;
    cout << "\n--- " << title << " Management ---\n";
    cout << "1. Add | 2. Update | 3. View | 4. Delete | 5. Back\nChoice: ";

    if (!(cin >> selection))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid selection.\n";
        return;
    }
    if (selection == 5)
        return;

    string type, date, newType;
    double amount;

    switch (selection)
    {
    case 1: // Add
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Name/Category: ";
        cin >> ws;
        getline(cin, type);
        cout << "Enter Date (YYYY-MM-DD): ";
        cin >> date;
        printStatusMessage(manager.add(amount, type, date), "Adding " + title);
        break;

    case 2: // Update
        cout << "Enter Old Name to Update: ";
        cin >> ws;
        getline(cin, type);
        cout << "Enter Date: ";
        cin >> date;
        cout << "Enter New Amount: ";
        cin >> amount;
        cout << "Enter New Name: ";
        cin >> ws;
        getline(cin, newType);
        printStatusMessage(manager.update(type, date, amount, newType), "Updating " + title);
        break;

    case 3: // View
    {
        vector<Finance *> records;
        manager.view(records);
        if (records.empty())
            cout << "No " << title << " records found.\n";
        else
        {
            cout << "\n--- " << title << " Records ---\n";
            for (Finance *f : records)
                cout << f->getDate() << " | " << left << setw(15) << f->getType() << " | " << f->getAmount() << " EGP" << endl;
        }
        break;
    }
    case 4: // Delete
        cout << "Enter Name to Delete: ";
        cin >> ws;
        getline(cin, type);
        cout << "Enter Date: ";
        cin >> date;
        printStatusMessage(manager.deleteRecord(type, date), "Deleting " + title);
        break;
    }
}

void handleExpenseWorkflow(ExpenseManagement &expense, BudgetManagement &budget, Notification &note)
{
    handleManagement(expense, "Expense");

    vector<Finance *> allExps;
    expense.view(allExps);

    if (!allExps.empty())
    {
        Finance *last = allExps.back();
        string cat = last->getType();
        string date = last->getDate();

        double limit = budget.getBudgetLimit(cat, date);
        if (limit > 0)
        {
            double totalSpent = Report::getTotalAmount(Report::filterByCategory(allExps, cat));
            int alert = note.getBudgetAlertLevel(totalSpent, limit);

            if (alert == 2)
                cout << YELLOW << "ALERT: Budget Exceeded for " << cat << "!" << RESET << endl;
            else if (alert == 1)
                cout << RED << "WARNING: Approaching limit for " << cat << "." << RESET << endl;
        }
    }
}

void showReportsMenu(IncomeManagement &incomeMgr, ExpenseManagement &expenseMgr)
{
    vector<Finance *> incs, exps;
    incomeMgr.view(incs);
    expenseMgr.view(exps);

    cout << "\n========================================";
    cout << "\n=       REPORTS CONTROL CENTER         =";
    cout << "\n========================================";
    cout << "\n1. Financial Summary";
    cout << "\n2. Detailed Category Report";
    cout << "\n3. Detailed Monthly Report";
    cout << "\n4. Back to Main Menu";
    cout << "\nChoice: ";

    int choice;
    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    switch (choice)
    {
    case 1:
    {
        double totalIncome = Report::getTotalAmount(incs);
        double totalExpense = Report::getTotalAmount(exps);

        cout << "\n--- Financial Summary ---";
        cout << "\nTotal Income:   " << fixed << setprecision(2) << totalIncome << " EGP";
        cout << "\nTotal Expenses: " << totalExpense << " EGP";
        cout << "\nNet Balance:    " << (totalIncome - totalExpense) << " EGP";
        cout << "\n-------------------------------\n";
        break;
    }
    case 2:
    {
        string cat;
        cout << "Enter Category Name: ";
        cin >> ws;
        getline(cin, cat);
        vector<Finance *> filtered = Report::filterByCategory(exps, cat);

        cout << "\n--- Detailed Category: [" << cat << "] ---" << endl;
        if (filtered.empty())
            cout << "No records found for this category.\n";
        for (Finance *f : filtered)
            cout << f->getDate() << " | " << f->getAmount() << " EGP" << endl;

        cout << "Total: " << Report::getTotalAmount(filtered) << " EGP\n";
        break;
    }
    case 3:
    {
        string month;
        cout << "Enter Month (YYYY-MM): ";
        cin >> month;
        vector<Finance *> filtered = Report::filterByMonth(exps, month);

        cout << "\n--- Monthly Details: [" << month << "] ---" << endl;
        if (filtered.empty())
            cout << "No records found for this month.\n";
        for (Finance *f : filtered)
            cout << f->getDate() << " | " << left << setw(12) << f->getType() << " | " << f->getAmount() << " EGP" << endl;

        cout << "Monthly Total: " << Report::getTotalAmount(filtered) << " EGP\n";
        break;
    }
    default:
        return;
    }
}

int main()
{
    IncomeManagement incomeMgr;
    ExpenseManagement expenseMgr;
    BudgetManagement budgetMgr;
    Notification note;

    int mainChoice = 0;
    while (mainChoice != 5)
    {
        cout << "\n========================================";
        cout << "\n=       PERSONAL FINANCE TRACKER       =";
        cout << "\n========================================";
        cout << "\n1. Income | 2. Expense | 3. Budget | 4. Reports | 5. Exit";
        cout << "\nSelection: ";

        if (!(cin >> mainChoice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (mainChoice)
        {
        case 1:
            handleManagement(incomeMgr, "Income");
            break;
        case 2:
            handleExpenseWorkflow(expenseMgr, budgetMgr, note);

            break;
        case 3:
            handleManagement(budgetMgr, "Budget");
            break;
        case 4:
            cout << "\n--- Summary Report ---\n";
            showReportsMenu(incomeMgr, expenseMgr);
            break;
        case 5:
            cout << "Exiting... Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}