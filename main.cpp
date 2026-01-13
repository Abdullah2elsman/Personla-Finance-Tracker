// #include <iostream>
// #include <vector>
// #include <string>
// // #include "Income.h"
// // #include "Expense.h"
// #include "Budget.h"
// #include "Notification.h"
// using namespace std;

// void showWelcomeMessage()
// {
//     cout << "============= Personal Finance Tracker Application =============" << endl;
//     cout << "Hello User! Welcome to Personal Finance Tracker Application." << endl;
//     cout << "This is your first time using the application." << endl;
//     cout << "this is you name: Guest, username: root, password: 123 \n\
//          Use the username to login to the application."
//          << endl;
// }

// void handleIncome(Income &income)
// {
//     int selection;
//     cout << "\n1. Add Income\n2. Update Incomes\n3. View Incomes \n4. Delete Income\nChoice: ";
//     cin >> selection;
//     if (selection == 1)
//     {
//         double amount;
//         string source, date;
//         cout << "Enter Amount: ";
//         cin >> amount;
//         cout << "Enter Source: ";
//         cin >> source;
//         cout << "Enter Date: ";
//         cin >> date;
//         int status = income.addIncome(amount, source, date);
//         if (status == -1)
//         {
//             cout << "Invalid Amount. Please enter an amount between 10 and 5000000." << endl;
//         }
//         else if (status == 0)
//         {
//             cout << "Failed to add income record." << endl;
//         }
//         else if (status == -2)
//         {
//             cout << "Income source already exists or Empty. Please use a different source or update it." << endl;
//         }
//         else
//         {
//             cout << "Income record added successfully." << endl;
//         }
//     }
//     else if (selection == 2)
//     {
//         string oldSource, newSource, newDate;
//         double newAmount;
//         cout << "Enter the source to Update: ";
//         cin >> oldSource;
//         cout << "Enter New Amount: ";
//         cin >> newAmount;
//         cout << "Enter New Source: ";
//         cin >> newSource;
//         cout << "Enter New Date: ";
//         cin >> newDate;
//         int status = income.updateIncome(oldSource, newAmount, newSource, newDate);
//         if (status == -1)
//         {
//             cout << "Invalid Amount. Please enter an amount between 10 and 5000000." << endl;
//         }
//         else if (status == 0)
//         {
//             cout << "Record not found." << endl;
//         }
//         else
//         {
//             cout << "Income record updated successfully." << endl;
//         }
//     }
//     else if (selection == 3)
//     {
//         vector<string> r;
//         income.viewIncomes(r);
//         for (auto s : r)
//             cout << s << endl;
//     }
//     else if (selection == 4)
//     {
//         string oldSource;
//         cout << "Enter the source to Delete: ";
//         cin >> oldSource;
//         int status = income.deleteIncome(oldSource);
//         if (status == 0)
//         {
//             cout << "Record not found." << endl;
//         }
//         else
//         {
//             cout << "Income record deleted successfully." << endl;
//         }
//     }
// }

// void handleExpense(Expense &expense, Budget &budget, Notification &note)
// {
//     int selection;
//     cout << "\n--- Expense Management ---\n";
//     cout << "1. Add Expense\n2. Update Expense\n3. View Expenses\n4. Delete Expense\nChoice: ";
//     cin >> selection;

//     if (selection == 1)
//     {
//         double amount;
//         string cat, date;
//         cout << "Enter Amount: ";
//         cin >> amount;
//         cout << "Enter Category: ";
//         cin >> cat;
//         cout << "Enter Date: ";
//         cin >> date;

//         double limit = budget.getLimitForCategory(cat);
//         if (limit <= 0)
//         {
//             cout << "Notice: No budget limit set for this category yet." << endl;
//         }

//         int status = expense.addExpense(amount, cat, date);
//         if (status == -1)
//         {
//             cout << "Error: Invalid Amount (Must be between 10 and 50,000)." << endl;
//             return;
//         }

//         cout << "Expense added successfully." << endl;

//         if (limit > 0)
//         {
//             double totalSpent = expense.getTotalSpentByCategory(cat);
//             int alertStatus = note.getBudgetAlertLevel(totalSpent, limit);

//             if (alertStatus == 2)
//             {
//                 cout << "\a!!! ALERT: Budget Exceeded for " << cat << " (" << totalSpent << "/" << limit << ") !!!" << endl;
//             }
//             else if (alertStatus == 1)
//             {
//                 cout << "!!! WARNING: You have reached the warning threshold for " << cat << " !!!" << endl;
//             }
//         }
//     }
//     else if (selection == 2)
//     {
//         string oldCat, newCat, newDate;
//         double newAmount;
//         cout << "Enter the category to Update: ";
//         cin >> oldCat;
//         cout << "Enter New Amount: ";
//         cin >> newAmount;
//         cout << "Enter New Category: ";
//         cin >> newCat;
//         cout << "Enter New Date: ";
//         cin >> newDate;
//         int status = expense.updateExpense(oldCat, newAmount, newCat, newDate);
//         if (status == 0)
//         {
//             cout << "Category not found." << endl;
//         }
//         else if (status == -1)
//         {
//             cout << "Invalid Amount. Please enter an amount between 10 and 100000." << endl;
//         }
//         else
//         {
//             cout << "Expense Category (" << oldCat << ") updated successfully to (" << newCat << ")." << endl;
//         }
//     }
//     else if (selection == 3)
//     {
//         vector<string> r;
//         expense.viewExpenses(r);
//         for (auto s : r)
//             cout << s << endl;
//     }
//     else if (selection == 4)
//     {
//         string cat;
//         cout << "Enter the category to Delete: ";
//         cin >> cat;
//         int status = expense.deleteExpense(cat);
//         if (status == 0)
//         {
//             cout << "Category not found." << endl;
//         }
//         else
//         {
//             cout << "Expense Category (" << cat << ") deleted successfully." << endl;
//         }
//     }
// }

// void handleBudget(Budget &bud)
// {
//     int selection;
//     cout << "\n1. Set Budget\n2. View Budgets\nChoice: ";
//     cin >> selection;
//     if (selection == 1)
//     {
//         string cat;
//         double limit;
//         cout << "Enter Category: ";
//         cin >> cat;
//         cout << "Enter Limit: ";
//         cin >> limit;
//         bud.setBudget(cat, limit);
//         cout << "Budget Processed Successfully." << endl;
//     }

//     if (selection == 2)
//     {
//         vector<string> records;
//         bud.viewBudgets(records);
//         for (string record : records)
//             cout << record << endl;
//         return;
//     }
// }

// // void generateReport(Income &inc, Expense &exp)
// // {
// //     double totalI = inc.getTotalIncome();
// //     double totalE = exp.getTotalExpenses();
// //     cout << "\n========== FINANCIAL REPORT (FR9) ==========" << endl;
// //     cout << "Total Income:   " << totalI << endl;
// //     cout << "Total Expenses: " << totalE << endl;
// //     cout << "Net Balance:    " << (totalI - totalE) << endl;
// //     cout << "============================================" << endl;
// // }

// int main()
// {
//     showWelcomeMessage();

//     Income income;
//     Expense expense;
//     Budget budget;
//     Notification note;

//     int choice;
//     while (choice != 5)
//     {
//         cout << "\n1. Income | 2. Expense | 3. Budget | 4. Report | 5. Exit\nSelection: ";
//         cin >> choice;

//         if (choice == 1)
//         {
//             handleIncome(income);
//         }
//         else if (choice == 2)
//         {
//             handleExpense(expense, budget, note);
//         }
//         else if (choice == 3)
//         {
//             handleBudget(budget);
//         }
//         else if (choice == 4)
//         {
//             // generateReport(income, expense);
//         }
//         else
//         {
//             cout << "Invalid Selection.";
//         }
//     }

//     // Hold this feature now

//     return 0;
// }