

//////////// THIS FILE I MADE IT WITH AI TO CHECK IF THE PROJECT WORK WELL OR NOT ////////////


#include <iostream>
#include <vector>
#include <cassert>
#include <sstream>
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

// Clean up test files
void cleanupTestFiles() {
    system("rm -f Income.txt Expense.txt Budget.txt users.txt");
}

void testIncomeCreation() {
    cout << "\n=== Testing Income Creation ===" << endl;
    
    // Test valid income
    Income income1(1000, "Salary", "2025-01-14");
    printTestResult("Valid income creation", 
        income1.getAmount() == 1000 && 
        income1.getSource() == "Salary" && 
        income1.getDate() == "2025-01-14");
    
    // Test invalid amount (too low)
    Income income2(5, "Bonus", "2025-01-14");
    printTestResult("Invalid amount (too low) rejected", income2.getAmount() == 0);
    
    // Test invalid amount (too high)
    Income income3(200000, "Lottery", "2025-01-14");
    printTestResult("Invalid amount (too high) rejected", income3.getAmount() == 0);
    
    // Test invalid date format
    Income income4(1000, "Salary", "14-01-2025");
    printTestResult("Invalid date format rejected", income4.getDate() == "");
    
    // Test empty source
    Income income5(1000, "", "2025-01-14");
    printTestResult("Empty source rejected", income5.getSource() == "");
    
    // Test getters work correctly
    Income income6(500, "Freelance", "2025-01-10");
    printTestResult("Getters work correctly", 
        income6.getAmount() == 500 && income6.getSource() == "Freelance");
}

void testExpenseCreation() {
    cout << "\n=== Testing Expense Creation ===" << endl;
    
    // Test valid expense
    Expense expense1(500, "Food", "2025-01-14");
    printTestResult("Valid expense creation",
        expense1.getAmount() == 500 &&
        expense1.getCategory() == "Food" &&
        expense1.getDate() == "2025-01-14");
    
    // Test invalid amount
    Expense expense2(5, "Transport", "2025-01-14");
    printTestResult("Invalid amount rejected", expense2.getAmount() == 0);
    
    // Test invalid date
    Expense expense3(500, "Food", "2025/01/14");
    printTestResult("Invalid date format rejected", expense3.getDate() == "");
}

void testIncomeManagement() {
    cout << "\n=== Testing Income Management ===" << endl;
    cleanupTestFiles();
    
    IncomeManagement income;
    
    // Test add income
    int status = income.add(1000, "Salary", "2025-01-14");
    printTestResult("Add valid income", status == SUCCESS);
    
    // Test add duplicate (same source and date)
    status = income.add(1000, "Salary", "2025-01-14");
    printTestResult("Reject duplicate income", status == EXISTS);
    
    // Test add different date same source
    status = income.add(1500, "Salary", "2025-01-15");
    printTestResult("Add same source different date", status == SUCCESS);
    
    // Test add invalid amount
    status = income.add(5, "Bonus", "2025-01-14");
    printTestResult("Reject invalid amount", status == INVALID_AMOUNT);
    
    // Test view incomes
    vector<Finance *> incomes;
    income.view(incomes);
    printTestResult("View returns correct count", incomes.size() == 2);
    
    // Test update income
    status = income.update("Salary", "2025-01-14", 1200, "Salary");
    printTestResult("Update existing income", status == SUCCESS);
    
    // Test update non-existent
    status = income.update("Bonus", "2025-01-14", 500, "Bonus");
    printTestResult("Update non-existent returns NOT_FOUND", status == NOT_FOUND);
    
    // Test delete income
    status = income.deleteRecord("Salary", "2025-01-14");
    printTestResult("Delete existing income", status == SUCCESS);
    
    // Test delete non-existent
    status = income.deleteRecord("Bonus", "2025-01-14");
    printTestResult("Delete non-existent returns NOT_FOUND", status == NOT_FOUND);
    
    // Test getTotalIncomeBySource
    income.add(1000, "Freelance", "2025-01-10");
    income.add(500, "Freelance", "2025-01-11");
    double total = income.getTotalIncomeBySource("Freelance");
    printTestResult("Calculate total by source", total == 1500);
}

void testExpenseManagement() {
    cout << "\n=== Testing Expense Management ===" << endl;
    cleanupTestFiles();
    
    ExpenseManagement expense;
    
    // Test add expense
    int status = expense.add(500, "Food", "2025-01-14");
    printTestResult("Add valid expense", status == SUCCESS);
    
    // Test add duplicate
    status = expense.add(500, "Food", "2025-01-14");
    printTestResult("Reject duplicate expense", status == EXISTS);
    
    // Test add different date
    status = expense.add(300, "Food", "2025-01-15");
    printTestResult("Add same category different date", status == SUCCESS);
    
    // Test view expenses
    vector<Finance *> expenses;
    expense.view(expenses);
    printTestResult("View returns correct count", expenses.size() == 2);
    
    // Test update expense
    status = expense.update("Food", "2025-01-14", 600, "Groceries");
    printTestResult("Update existing expense", status == SUCCESS);
    
    // Test delete expense
    status = expense.deleteRecord("Groceries", "2025-01-14");
    printTestResult("Delete existing expense", status == SUCCESS);
    
    // Test getTotalSpentByCategory
    expense.add(200, "Transport", "2025-01-10");
    expense.add(150, "Transport", "2025-01-11");
    double total = expense.getTotalSpentByCategory("Transport");
    printTestResult("Calculate total by category", total == 350);
}

void testBudget() {
    cout << "\n=== Testing Budget Management ===" << endl;
    cleanupTestFiles();
    
    BudgetManagement budget;
    
    // Test add budget
    int status = budget.add(2000.50, "Food", "2025-01-01");
    printTestResult("Add valid budget", status == SUCCESS);
    
    // Test get budget limit
    double limit = budget.getBudgetLimit("Food", "2025-01-15");
    printTestResult("Get budget limit returns double", limit > 2000 && limit < 2001);
    
    // Test update existing budget
    status = budget.update("Food", "2025-01-01", 2500.75, "Food");
    printTestResult("Update existing budget", status == SUCCESS);
    
    limit = budget.getBudgetLimit("Food", "2025-01-15");
    printTestResult("Updated budget retrieved correctly", limit > 2500 && limit < 2501);
    
    // Test invalid budget (negative)
    status = budget.add(-100, "Transport", "2025-01-01");
    printTestResult("Reject negative budget", status == INVALID_AMOUNT);
    
    // Test invalid budget (too high)
    status = budget.add(150000, "Transport", "2025-01-01");
    printTestResult("Reject excessive budget", status == INVALID_AMOUNT);
    
    // Test get non-existent category
    limit = budget.getBudgetLimit("Entertainment", "2025-01-01");
    printTestResult("Non-existent category returns 0", limit == 0);
    
    // Test view budgets
    budget.add(500, "Transport", "2025-01-01");
    budget.add(300, "Entertainment", "2025-01-01");
    vector<Finance *> budgets;
    budget.view(budgets);
    printTestResult("View budgets returns correct count", budgets.size() == 3);
}

void testNotification() {
    cout << "\n=== Testing Notification System ===" << endl;
    
    Notification note;
    
    // Test safe spending (below threshold)
    int alertLevel = note.getBudgetAlertLevel(500, 2000);
    printTestResult("Safe spending level", alertLevel == 0);
    
    // Test warning threshold (80%)
    alertLevel = note.getBudgetAlertLevel(1600, 2000);
    printTestResult("Warning threshold reached", alertLevel == 1);
    
    // Test exceeded budget
    alertLevel = note.getBudgetAlertLevel(2100, 2000);
    printTestResult("Budget exceeded", alertLevel == 2);
    
    // Test custom warning threshold (90%)
    alertLevel = note.getBudgetAlertLevel(1850, 2000, 0.9);
    printTestResult("Custom warning threshold", alertLevel == 1);
    
    // Test spending percentage
    double percentage = note.getSpendingPercentage(500, 2000);
    printTestResult("Calculate spending percentage", percentage == 25.0);
    
    // Test with zero limit
    alertLevel = note.getBudgetAlertLevel(100, 0);
    printTestResult("Zero limit returns -1", alertLevel == -1);
}

void testEdgeCases() {
    cout << "\n=== Testing Edge Cases ===" << endl;
    cleanupTestFiles();
    
    // Test boundary amounts
    Income income1(10, "Test", "2025-01-14");
    printTestResult("Minimum valid amount (10)", income1.getAmount() == 10);
    
    Income income2(100000, "Test", "2025-01-14");
    printTestResult("Maximum valid amount (100000)", income2.getAmount() == 100000);
    
    Income income3(9.99, "Test", "2025-01-14");
    printTestResult("Below minimum rejected", income3.getAmount() == 0);
    
    Income income4(100000.01, "Test", "2025-01-14");
    printTestResult("Above maximum rejected", income4.getAmount() == 0);
    
    // Test date validation
    Income income5(100, "Test", "2025-12-31");
    printTestResult("Valid date format YYYY-MM-DD", income5.getDate() == "2025-12-31");
    
    Income income6(100, "Test", "25-01-14");
    printTestResult("Invalid date format YY-MM-DD rejected", income6.getDate() == "");
    
    Income income7(100, "Test", "2025-1-1");
    printTestResult("Invalid date format (no padding) rejected", income7.getDate() == "");
}

void testPersistence() {
    cout << "\n=== Testing Data Persistence ===" << endl;
    cleanupTestFiles();
    
    // Add data
    {
        IncomeManagement income;
        income.add(1000, "Salary", "2025-01-14");
        income.add(500, "Freelance", "2025-01-15");
    }
    
    // Load data in new instance
    {
        IncomeManagement income;
        vector<Finance *> incomes;
        income.view(incomes);
        printTestResult("Data persisted and loaded", incomes.size() == 2);
        
        if (incomes.size() > 0) {
            printTestResult("Loaded data has correct values", 
                incomes[0]->getAmount() == 1000 || incomes[0]->getAmount() == 500);
        }
    }
    
    // Test expense persistence
    {
        ExpenseManagement expense;
        expense.add(300, "Food", "2025-01-14");
    }
    
    {
        ExpenseManagement expense;
        vector<Finance *> expenses;
        expense.view(expenses);
        printTestResult("Expense data persisted", expenses.size() == 1);
    }
    
    // Test budget persistence
    {
        BudgetManagement budget;
        budget.add(2000, "Food", "2025-01-01");
    }
    
    {
        BudgetManagement budget;
        double limit = budget.getBudgetLimit("Food", "2025-01-15");
        printTestResult("Budget data persisted", limit == 2000);
    }
}

void testMemoryManagement() {
    cout << "\n=== Testing Memory Management ===" << endl;
    cleanupTestFiles();
    
    // Test that objects are properly cleaned up
    {
        IncomeManagement income;
        for (int i = 0; i < 20; i++) {
            stringstream ss;
            ss << "2025-01-";
            if (i + 1 < 10) ss << "0";
            ss << (i + 1);
            income.add(100 + i, "Source" + to_string(i), ss.str());
        }
        vector<Finance *> incomes;
        income.view(incomes);
        printTestResult("Large dataset handled", incomes.size() == 20);
    }
    // Destructor should clean up all memory
    printTestResult("Memory cleanup (no crash)", true);
}

int main() {
    cout << "========================================" << endl;
    cout << "  Personal Finance Tracker Test Suite  " << endl;
    cout << "========================================" << endl;
    
    testIncomeCreation();
    testExpenseCreation();
    testIncomeManagement();
    testExpenseManagement();
    testBudget();
    testNotification();
    testEdgeCases();
    testPersistence();
    testMemoryManagement();
    
    cout << "\n========================================" << endl;
    cout << "           Test Results Summary         " << endl;
    cout << "========================================" << endl;
    cout << "Tests Passed: " << testsPassed << endl;
    cout << "Tests Failed: " << testsFailed << endl;
    cout << "Total Tests:  " << (testsPassed + testsFailed) << endl;
    
    if (testsFailed == 0) {
        cout << "\n🎉 All tests passed! 🎉" << endl;
    } else {
        cout << "\n⚠️  Some tests failed. Please review." << endl;
    }
    
    cleanupTestFiles();
    return testsFailed;
}
