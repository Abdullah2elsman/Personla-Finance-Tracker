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

void printStatusMessage(int status, string action)
{
    switch (status)
    {
    case SUCCESS:
        cout << "Success: " << action << " completed successfully." << endl;
        break;
    case INVALID_DATE:
        cout << "Error: Invalid Date format! Use YYYY-MM-DD." << endl;
        break;
    case INVALID_AMOUNT:
        cout << "Error: Amount must be between 10 and 5,000,000." << endl;
        break;
    case INVALID_TYPE:
        cout << "Error: Name/Source cannot be empty." << endl;
        break;
    case EXISTS:
        cout << "Notice: Record already exists for this date." << endl;
        break;
    case NOT_FOUND:
        cout << "Error: No matching record found." << endl;
        break;
    default:
        cout << "Unexpected error. Code: " << status << endl;
    }
}

void handleIncome(IncomeManagement &income)
{
    int selection;
    cout << "\n--- Income Management ---\n";
    cout << "1. Add | 2. Update | 3. View | 4. Delete\nChoice: ";

    // To check is a number
    if (!(cin >> selection))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number.\n";
        return;
    }

    string source, date, newSource;
    double amount;

    switch (selection)
    {
    case 1: // Add
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Source (Name): ";
        cin >> ws; 
        getline(cin, source);
        cout << "Enter Date (YYYY-MM-DD): ";
        cin >> date;

        printStatusMessage(income.add(amount, source, date), "Adding Income");
        break;

    case 2: // Update
        cout << "Enter the old source to Update: ";
        cin >> ws;
        getline(cin, source);
        cout << "Enter Date (YYYY-MM-DD): ";
        cin >> date;
        cout << "Enter New Amount: ";
        cin >> amount;
        cout << "Enter New Source: ";
        cin >> ws;
        getline(cin, newSource);

        printStatusMessage(income.update(source, date, amount, newSource), "Updating Income");
        break;

    case 3: // View
    {
        vector<Finance *> incomes;
        income.view(incomes);
        if (incomes.empty())
        {
            cout << "No income records found." << endl;
        }
        else
        {
            cout << "\n--- Income Records ---\n";
            for (Finance *f : incomes)
            {
                cout << "Date: " << f->getDate()
                     << " | Source: " << f->getType()
                     << " | Amount: " << f->getAmount() << " EGP" << endl;
            }
        }
    }
    break;

    case 4: // Delete
        cout << "Enter the source to Delete: ";
        cin >> ws;
        getline(cin, source);
        cout << "Enter the date (YYYY-MM-DD): ";
        cin >> date;

        printStatusMessage(income.deleteRecord(source, date), "Deleting Income");
        break;

    default:
        cout << "Invalid selection. Please choose from 1 to 4." << endl;
        break;
    }
}

void handleExpense(ExpenseManagement &expense, Budget &budget, Notification &note)
{
    int selection;
    cout << "\n--- Expense Management ---\n";
    cout << "1. Add | 2. Update | 3. View | 4. Delete\nChoice: ";

    if (!(cin >> selection))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return;
    }

    string cat, date, newCat;
    double amount;

    switch (selection)
    {
    case 1: // Add
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Category (Name): ";
        cin >> ws;
        getline(cin, cat);
        cout << "Enter Date (YYYY-MM-DD): ";
        cin >> date;

        {
            int status = expense.add(amount, cat, date);
            printStatusMessage(status, "Adding Expense");

            if (status == SUCCESS)
            {
                double limit = budget.getLimitForCategory(cat);
                if (limit > 0)
                {
                    double totalSpent = expense.getTotalSpentByCategory(cat);
                    int alertStatus = note.getBudgetAlertLevel(totalSpent, limit);

                    if (alertStatus == 2)
                        cout << "\a⚠️ !!! ALERT: Budget Exceeded for " << cat << " (" << totalSpent << "/" << limit << ") !!!" << endl;
                    else if (alertStatus == 1)
                        cout << "ℹ️ !!! WARNING: You are approaching the limit for " << cat << " !!!" << endl;
                }
                else
                {
                    cout << "Note: No budget limit set for " << cat << "." << endl;
                }
            }
        }
        break;

    case 2: // Update
        cout << "Old Category to Update: ";
        cin >> ws;
        getline(cin, cat);
        cout << "Date of record: ";
        cin >> date;
        cout << "New Amount: ";
        cin >> amount;
        cout << "New Category Name: ";
        cin >> ws;
        getline(cin, newCat);
        
        printStatusMessage(expense.update(cat, date, amount, newCat), "Updating Expense");
        break;

    case 3: // View
    {
        vector<Finance *> expenses;
        expense.view(expenses);
        if (expenses.empty())
        {
            cout << "No expenses found." << endl;
        }
        else
        {
            cout << "\n--- Expense Records ---\n";
            for (Finance *e : expenses)
                cout << e->getDate() << " | " << e->getType() << " | " << e->getAmount() << " EGP" << endl;
        }
    }
    break;

    case 4: // Delete
        cout << "Category to Delete: ";
        cin >> ws;
        getline(cin, cat);
        cout << "Date of record: ";
        cin >> date;
        
        printStatusMessage(expense.deleteRecord(cat, date), "Deleting Expense");
        break;

    default:
        cout << "Invalid selection." << endl;
        break;
    }
}

void handleBudget(Budget &bud)
{
    int selection;
    cout << "\n--- Budget Management ---\n";
    cout << "1. Set/Update Budget\n2. View All Budgets\nChoice: ";

    // فحص مدخلات القائمة
    if (!(cin >> selection))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number.\n";
        return;
    }

    string cat;
    double limit;

    switch (selection)
    {
    case 1: // Set Budget
        cout << "Enter Category Name: ";
        cin >> ws; // لتنظيف الـ Buffer قبل getline
        getline(cin, cat);
        cout << "Enter Monthly Limit: ";
        
        if (!(cin >> limit) || limit < 0) {
            cout << "❌ Invalid limit. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            bud.setBudget(cat, limit);
            cout << "Budget for (" << cat << ") has been set to " << limit << " EGP successfully." << endl;
        }
        break;

    case 2: // View Budgets
    {
        vector<string> records;
        bud.viewBudgets(records);
        
        if (records.empty()) {
            cout << "No budgets have been set yet." << endl;
        } else {
            cout << "\n--- Current Budgets ---\n";
            for (const string &record : records) {
                cout << "• " << record << endl;
            }
        }
    }
    break;

    default:
        cout << "Invalid selection. Please choose 1 or 2." << endl;
        break;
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

    int choice = 0;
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
            // handleBudget(budget);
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