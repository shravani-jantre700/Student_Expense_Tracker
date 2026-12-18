#include <gtest/gtest.h>

extern "C"
{
    #include "budget_report.h"
}

/* Helper function to create an expense */
Expense createTestExpense(int id, int date, double amount)
{
    Expense expense = {};

    expense.expense_id = id;
    expense.date = date;
    expense.category = FOOD;
    expense.amount = amount;

    const char description[] = "Test expense";

    for (int i = 0; description[i] != '\0'; i++)
    {
        expense.description[i] = description[i];
    }

    return expense;
}

/* Test 1: Successfully set monthly budget */
TEST(BudgetReportTest, SetMonthlyBudget)
{
    Budget budgets[MAX_BUDGETS] = {};
    int count = 0;

    EXPECT_EQ(setMonthlyBudget(budgets, &count, 12, 2026, 5000.00),
              STATUS_SUCCESS);

    EXPECT_EQ(count, 1);
    EXPECT_DOUBLE_EQ(budgets[0].budget_amount, 5000.00);
}

/* Test 2: Update existing monthly budget */
TEST(BudgetReportTest, UpdateMonthlyBudget)
{
    Budget budgets[MAX_BUDGETS] = {};
    int count = 0;

    setMonthlyBudget(budgets, &count, 12, 2026, 5000.00);

    EXPECT_EQ(setMonthlyBudget(budgets, &count, 12, 2026, 7000.00),
              STATUS_SUCCESS);

    EXPECT_EQ(count, 1);
    EXPECT_DOUBLE_EQ(budgets[0].budget_amount, 7000.00);
}

/* Test 3: Reject zero budget */
TEST(BudgetReportTest, RejectZeroBudget)
{
    Budget budgets[MAX_BUDGETS] = {};
    int count = 0;

    EXPECT_EQ(setMonthlyBudget(budgets, &count, 12, 2026, 0.00),
              STATUS_INVALID_INPUT);
}

/* Test 4: Reject invalid month */
TEST(BudgetReportTest, RejectInvalidMonth)
{
    Budget budgets[MAX_BUDGETS] = {};
    int count = 0;

    EXPECT_EQ(setMonthlyBudget(budgets, &count, 13, 2026, 5000.00),
              STATUS_INVALID_INPUT);
}

/* Test 5: Calculate monthly expenses */
TEST(BudgetReportTest, CalculateMonthlyExpenses)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;
    double total = 0.0;

    expenses[count++] = createTestExpense(1, 20261205, 150.00);
    expenses[count++] = createTestExpense(2, 20261210, 250.00);
    expenses[count++] = createTestExpense(3, 20261115, 100.00);

    EXPECT_EQ(calculateMonthlyExpenses(expenses, count, 12, 2026, &total),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(total, 400.00);
}

/* Test 6: No expenses in selected month */
TEST(BudgetReportTest, NoExpensesInMonth)
{
    Expense expenses[MAX_EXPENSES] = {};
    double total = -1.0;

    EXPECT_EQ(calculateMonthlyExpenses(expenses, 0, 12, 2026, &total),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(total, 0.00);
}

/* Test 7: Calculate remaining budget */
TEST(BudgetReportTest, CalculateRemainingBudget)
{
    double remaining = 0.0;

    EXPECT_EQ(calculateRemainingBudget(5000.00, 2000.00, &remaining),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(remaining, 3000.00);
}

/* Test 8: Budget fully spent */
TEST(BudgetReportTest, FullySpentBudget)
{
    double remaining = -1.0;

    EXPECT_EQ(calculateRemainingBudget(5000.00, 5000.00, &remaining),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(remaining, 0.00);
}

/* Test 9: Spending exceeds budget */
TEST(BudgetReportTest, SpendingExceedsBudget)
{
    double remaining = 0.0;

    EXPECT_EQ(calculateRemainingBudget(5000.00, 6000.00, &remaining),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(remaining, -1000.00);
}

/* Test 10: Reject null remaining amount pointer */
TEST(BudgetReportTest, RejectNullRemainingPointer)
{
    EXPECT_EQ(calculateRemainingBudget(5000.00, 2000.00, nullptr),
              STATUS_INVALID_ARGUMENT);
}