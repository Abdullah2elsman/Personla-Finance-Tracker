

//////////// THIS FILE I MADE IT WITH AI TO CHECK IF THE PROJECT WORK WELL OR NOT ////////////

#include <iostream>
#include <vector>
#include "Income.h"
#include "Expense.h"
#include "Budget.h"
#include "IncomeManagement.h"
#include "ExpenseManagement.h"
#include "BudgetManagement.h"
#include "Notification.h"
#include "Status.h"

using namespace std;

int testsPassed = 0;
int testsFailed = 0;

void printTestResult(string testName, bool passed) {
    if (passed) {
        cout << "✓ " << testName << endl;
        testsPassed++;
    } else {
        cout << "✗ " << testName << " FAILED" << endl;
        testsFailed++;
    }
}

void cleanupTestFiles() {
    system("rm -f Income.txt Expense.txt Budget.txt");
}

void testRealWorldScenario() {
    cout << "\n=== Real World Scenario Test ===" << endl;
    cleanupTestFiles();
    
    IncomeManagement income;
    ExpenseManagement expense;
    BudgetManagement budget;
    Notification notification;
    
    // Scenario: User receives salary and sets budgets
    cout << "\n--- Month: January 2025 ---" << endl;
    
    // Add income
    income.add(5000, "Salary", "2025-01-01");
    income.add(500, "Freelance", "2025-01-15");
    
    vector<Finance *> incomes;
    income.view(incomes);
    printTestResult("Added 2 income sources", incomes.size() == 2);
    
    // Set budgets for different categories
    budget.add(1500, "Food", "2025-01-01");
    budget.add(500, "Transport", "2025-01-01");
    budget.add(300, "Entertainment", "2025-01-01");
    
    vector<Finance *> budgets;
    budget.view(budgets);
    printTestResult("Set 3 budget categories", budgets.size() == 3);
    
    // Add expenses throughout the month
    expense.add(200, "Food", "2025-01-05");
    expense.add(150, "Food", "2025-01-10");
    expense.add(300, "Food", "2025-01-15");
    expense.add(100, "Transport", "2025-01-07");
    expense.add(80, "Transport", "2025-01-14");
    expense.add(50, "Entertainment", "2025-01-20");
    
    vector<Finance *> expenses;
    expense.view(expenses);
    printTestResult("Added 6 expenses", expenses.size() == 6);
    
    // Check spending against budgets
    double foodSpent = expense.getTotalSpentByCategory("Food");
    double foodBudget = budget.getBudgetLimit("Food", "2025-01-15");
    printTestResult("Food spending tracked correctly", foodSpent == 650);
    
    int foodAlert = notification.getBudgetAlertLevel(foodSpent, foodBudget);
    printTestResult("Food budget within safe range", foodAlert == 0);
    
    double transportSpent = expense.getTotalSpentByCategory("Transport");
    double transportBudget = budget.getBudgetLimit("Transport", "2025-01-15");
    printTestResult("Transport spending tracked", transportSpent == 180);
    
    int transportAlert = notification.getBudgetAlertLevel(transportSpent, transportBudget);
    printTestResult("Transport budget within safe range", transportAlert == 0);
    
    // Calculate total income vs expenses
    double totalIncome = 0;
    for (Finance *inc : incomes) {
        totalIncome += inc->getAmount();
    }
    
    double totalExpenses = 0;
    for (Finance *exp : expenses) {
        totalExpenses += exp->getAmount();
    }
    
    double netBalance = totalIncome - totalExpenses;
    printTestResult("Net balance is positive", netBalance > 0);
    printTestResult("Net balance calculated correctly", netBalance == 4620);
    
    cout << "\n--- Financial Summary ---" << endl;
    cout << "Total Income:    $" << totalIncome << endl;
    cout << "Total Expenses:  $" << totalExpenses << endl;
    cout << "Net Balance:     $" << netBalance << endl;
}

void testBudgetAlertScenario() {
    cout << "\n=== Budget Alert Scenario Test ===" << endl;
    cleanupTestFiles();
    
    ExpenseManagement expense;
    BudgetManagement budget;
    Notification notification;
    
    // Set a tight budget
    budget.add(1000, "Shopping", "2025-01-01");
    double shoppingBudget = budget.getBudgetLimit("Shopping", "2025-01-15");
    
    // Gradually add expenses
    expense.add(300, "Shopping", "2025-01-05");
    double spent = expense.getTotalSpentByCategory("Shopping");
    int alert = notification.getBudgetAlertLevel(spent, shoppingBudget);
    printTestResult("30% spent - Safe level", alert == 0);
    
    expense.add(400, "Shopping", "2025-01-10");
    spent = expense.getTotalSpentByCategory("Shopping");
    alert = notification.getBudgetAlertLevel(spent, shoppingBudget);
    printTestResult("70% spent - Still safe", alert == 0);
    
    expense.add(150, "Shopping", "2025-01-15");
    spent = expense.getTotalSpentByCategory("Shopping");
    alert = notification.getBudgetAlertLevel(spent, shoppingBudget);
    printTestResult("85% spent - Warning triggered", alert == 1);
    
    expense.add(200, "Shopping", "2025-01-20");
    spent = expense.getTotalSpentByCategory("Shopping");
    alert = notification.getBudgetAlertLevel(spent, shoppingBudget);
    printTestResult("105% spent - Alert triggered", alert == 2);
    
    double percentage = notification.getSpendingPercentage(spent, shoppingBudget);
    printTestResult("Spending percentage calculated", percentage > 100);
}

void testUpdateScenario() {
    cout << "\n=== Update Scenario Test ===" << endl;
    cleanupTestFiles();
    
    IncomeManagement income;
    ExpenseManagement expense;
    
    // Add initial records
    income.add(3000, "Salary", "2025-01-01");
    expense.add(500, "Food", "2025-01-05");
    
    // User realizes they made a mistake in the amount
    int status = income.update("Salary", "2025-01-01", 3500, "Salary");
    printTestResult("Income amount updated", status == SUCCESS);
    
    vector<Finance *> incomes;
    income.view(incomes);
    printTestResult("Updated income reflects new amount", incomes[0]->getAmount() == 3500);
    
    // User wants to recategorize an expense
    status = expense.update("Food", "2025-01-05", 500, "Groceries");
    printTestResult("Expense category updated", status == SUCCESS);
    
    vector<Finance *> expenses;
    expense.view(expenses);
    printTestResult("Updated expense reflects new category", expenses[0]->getType() == "Groceries");
}

void testDeleteScenario() {
    cout << "\n=== Delete Scenario Test ===" << endl;
    cleanupTestFiles();
    
    ExpenseManagement expense;
    
    // Add multiple expenses
    expense.add(100, "Coffee", "2025-01-05");
    expense.add(200, "Lunch", "2025-01-05");
    expense.add(50, "Snacks", "2025-01-05");
    
    vector<Finance *> expenses;
    expense.view(expenses);
    int initialCount = expenses.size();
    printTestResult("Initial expenses added", initialCount == 3);
    
    // Delete one expense
    int status = expense.deleteRecord("Coffee", "2025-01-05");
    printTestResult("Expense deleted successfully", status == SUCCESS);
    
    expenses.clear();
    expense.view(expenses);
    printTestResult("Expense count decreased", expenses.size() == initialCount - 1);
    
    // Try to delete the same expense again
    status = expense.deleteRecord("Coffee", "2025-01-05");
    printTestResult("Cannot delete already deleted expense", status == NOT_FOUND);
}

void testMultipleMonthsBudget() {
    cout << "\n=== Multiple Months Budget Test ===" << endl;
    cleanupTestFiles();
    
    BudgetManagement budget;
    ExpenseManagement expense;
    
    // Set budgets for different months
    budget.add(1000, "Food", "2025-01-01");
    budget.add(1200, "Food", "2025-02-01");
    
    // Add expenses in January
    expense.add(500, "Food", "2025-01-15");
    expense.add(300, "Food", "2025-01-20");
    
    // Add expenses in February
    expense.add(600, "Food", "2025-02-10");
    
    // Check January budget
    double janBudget = budget.getBudgetLimit("Food", "2025-01-15");
    printTestResult("January budget retrieved", janBudget == 1000);
    
    // Check February budget
    double febBudget = budget.getBudgetLimit("Food", "2025-02-15");
    printTestResult("February budget retrieved", febBudget == 1200);
    
    // Total expenses across both months
    double totalFoodExpenses = expense.getTotalSpentByCategory("Food");
    printTestResult("Total food expenses across months", totalFoodExpenses == 1400);
}

void testDateValidation() {
    cout << "\n=== Date Validation Test ===" << endl;
    
    // Test various invalid date formats
    Income income1(100, "Test", "2025-13-01"); // Invalid month
    printTestResult("Invalid month rejected", income1.getDate() == "");
    
    Income income2(100, "Test", "2025-02-30"); // Invalid day for February
    printTestResult("Invalid day for February rejected", income2.getDate() == "");
    
    Income income3(100, "Test", "2025-04-31"); // Invalid day for April
    printTestResult("Invalid day for April rejected", income3.getDate() == "");
    
    Income income4(100, "Test", "2024-02-29"); // Valid leap year
    printTestResult("Leap year date accepted", income4.getDate() == "2024-02-29");
    
    Income income5(100, "Test", "2025-02-29"); // Invalid non-leap year
    printTestResult("Non-leap year Feb 29 rejected", income5.getDate() == "");
    
    Income income6(100, "Test", "1999-01-01"); // Year too old
    printTestResult("Year before 2000 rejected", income6.getDate() == "");
    
    Income income7(100, "Test", "2101-01-01"); // Year too far
    printTestResult("Year after 2100 rejected", income7.getDate() == "");
}

void testConcurrentOperations() {
    cout << "\n=== Concurrent Operations Test ===" << endl;
    cleanupTestFiles();
    
    IncomeManagement income;
    
    // Simulate multiple operations in sequence
    income.add(1000, "Salary", "2025-01-01");
    income.add(500, "Bonus", "2025-01-15");
    income.update("Salary", "2025-01-01", 1200, "Salary");
    income.add(300, "Freelance", "2025-01-20");
    income.deleteRecord("Bonus", "2025-01-15");
    
    vector<Finance *> incomes;
    income.view(incomes);
    printTestResult("Concurrent operations handled correctly", incomes.size() == 2);
    
    // Verify the remaining records
    bool hasSalary = false;
    bool hasFreelance = false;
    bool hasBonus = false;
    
    for (Finance *inc : incomes) {
        if (inc->getType() == "Salary" && inc->getAmount() == 1200) hasSalary = true;
        if (inc->getType() == "Freelance") hasFreelance = true;
        if (inc->getType() == "Bonus") hasBonus = true;
    }
    
    printTestResult("Updated salary exists", hasSalary);
    printTestResult("Freelance exists", hasFreelance);
    printTestResult("Deleted bonus doesn't exist", !hasBonus);
}

int main() {
    cout << "========================================" << endl;
    cout << "    Integration & Scenario Tests       " << endl;
    cout << "========================================" << endl;
    
    testRealWorldScenario();
    testBudgetAlertScenario();
    testUpdateScenario();
    testDeleteScenario();
    testMultipleMonthsBudget();
    testDateValidation();
    testConcurrentOperations();
    
    cout << "\n========================================" << endl;
    cout << "           Test Results Summary         " << endl;
    cout << "========================================" << endl;
    cout << "Tests Passed: " << testsPassed << endl;
    cout << "Tests Failed: " << testsFailed << endl;
    cout << "Total Tests:  " << (testsPassed + testsFailed) << endl;
    
    if (testsFailed == 0) {
        cout << "\n🎉 All integration tests passed! 🎉" << endl;
    } else {
        cout << "\n⚠️  Some tests failed. Please review." << endl;
    }
    
    cleanupTestFiles();
    return testsFailed;
}
