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

using namespace std;

void printStatusMessage(int status, string action) {
    if (status > 0) {
        cout << "✅ Success: " << action << " completed." << endl;
        return;
    }
    
    switch (status) {
        case INVALID_DATE:   cout << "❌ Error: Invalid Date format (YYYY-MM-DD)." << endl; break;
        case INVALID_AMOUNT: cout << "❌ Error: Invalid Amount (Must be between 10 and 100,000)." << endl; break;
        case EXISTS:         cout << "⚠️ Notice: Record already exists." << endl; break;
        case NOT_FOUND:      cout << "❓ Error: Record not found." << endl; break;
        default:             cout << "❗ Unexpected error occurred (Code: " << status << ")." << endl;
    }
}

void handleManagement(Management &manager, string title) {
    int selection;
    cout << "\n--- " << title << " Management ---\n";
    cout << "1. Add | 2. Update | 3. View | 4. Delete | 5. Back\nChoice: ";
    
    if (!(cin >> selection)) {
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Invalid selection.\n"; return;
    }
    if (selection == 5) return;

    string type, date, newType;
    double amount;

    switch (selection) {
        case 1: // Add
            cout << "Enter Amount: "; cin >> amount;
            cout << "Enter Name/Category: "; cin >> ws; getline(cin, type);
            cout << "Enter Date (YYYY-MM-DD): "; cin >> date;
            printStatusMessage(manager.add(amount, type, date), "Adding " + title);
            break;

        case 2: // Update
            cout << "Enter Old Name to Update: "; cin >> ws; getline(cin, type);
            cout << "Enter Date: "; cin >> date;
            cout << "Enter New Amount: "; cin >> amount;
            cout << "Enter New Name: "; cin >> ws; getline(cin, newType);
            printStatusMessage(manager.update(type, date, amount, newType), "Updating " + title);
            break;

        case 3: // View
        {
            vector<Finance *> records;
            manager.view(records);
            if (records.empty()) cout << "No " << title << " records found.\n";
            else {
                cout << "\n--- " << title << " Records ---\n";
                for (Finance *f : records)
                    cout << f->getDate() << " | " << left << setw(15) << f->getType() << " | " << f->getAmount() << " EGP" << endl;
            }
            break;
        }
        case 4: // Delete
            cout << "Enter Name to Delete: "; cin >> ws; getline(cin, type);
            cout << "Enter Date: "; cin >> date;
            printStatusMessage(manager.deleteRecord(type, date), "Deleting " + title);
            break;
    }
}

void handleExpenseWorkflow(ExpenseManagement &expense, BudgetManagement &budget, Notification &note) {
    handleManagement(expense, "Expense");

    cout << "\n[System] Checking budget limits..." << endl;
    // (يمكنك إضافة منطق هنا لجلب فئة معينة، أو تركها كخطوة View لاحقة)
}

int main() {
    IncomeManagement incomeMgr;
    ExpenseManagement expenseMgr;
    BudgetManagement budgetMgr;
    Notification note;

    int mainChoice = 0;
    while (mainChoice != 5) {
        cout << "\n========================================";
        cout << "\n   PERSONAL FINANCE TRACKER (2026)";
        cout << "\n========================================";
        cout << "\n1. Income | 2. Expense | 3. Budget | 4. Reports | 5. Exit";
        cout << "\nSelection: ";
        
        if (!(cin >> mainChoice)) {
            cin.clear(); cin.ignore(1000, '\n'); continue;
        }

        switch (mainChoice) {
            case 1:
                handleManagement(incomeMgr, "Income");
                break;
            case 2:
                handleManagement(expenseMgr, "Expense");
                // بعد إضافة مصروف، نقوم بعرض تنبيه سريع لو الميزانية تخطت
                // (هنا يمكنك استدعاء دالة checkBudgetAlerts)
                break;
            case 3:
                handleManagement(budgetMgr, "Budget");
                break;
            case 4:
                cout << "\n--- Summary Report ---\n";
                // هنا تنادي دوال الـ Total من الـ Managers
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