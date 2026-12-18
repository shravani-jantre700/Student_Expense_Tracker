#include <gtest/gtest.h>

extern "C"
{
    #include "expense.h"
}

/* Helper function to create a valid expense */
Expense createExpense(int id, double amount)
{
    Expense expense = {};

    expense.expense_id = id;
    expense.date = 20261218;
    expense.category = FOOD;
    expense.amount = amount;

    const char description[] = "College lunch";

    for (int i = 0; description[i] != '\0'; i++)
    {
        expense.description[i] = description[i];
    }

    return expense;
}

/* Test 1: Successfully add expense */
TEST(ExpenseTest, AddValidExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense expense = createExpense(1, 150.00);

    EXPECT_EQ(addExpense(expenses, &count, &expense), STATUS_SUCCESS);
    EXPECT_EQ(count, 1);
}

/* Test 2: Reject duplicate expense ID */
TEST(ExpenseTest, RejectDuplicateExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense first = createExpense(1, 150.00);
    Expense second = createExpense(1, 200.00);

    addExpense(expenses, &count, &first);

    EXPECT_EQ(addExpense(expenses, &count, &second), STATUS_DUPLICATE);
    EXPECT_EQ(count, 1);
}

/* Test 3: Reject invalid amount */
TEST(ExpenseTest, RejectInvalidAmount)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense expense = createExpense(1, -50.00);

    EXPECT_EQ(addExpense(expenses, &count, &expense), STATUS_INVALID_INPUT);
    EXPECT_EQ(count, 0);
}

/* Test 4: Reject null expense pointer */
TEST(ExpenseTest, RejectNullExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    EXPECT_EQ(addExpense(expenses, &count, nullptr),
              STATUS_INVALID_ARGUMENT);
}

/* Test 5: Find existing expense */
TEST(ExpenseTest, FindExistingExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense expense = createExpense(5, 250.00);

    addExpense(expenses, &count, &expense);

    EXPECT_EQ(findExpenseById(expenses, count, 5), 0);
}

/* Test 6: Expense not found */
TEST(ExpenseTest, FindMissingExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    EXPECT_EQ(findExpenseById(expenses, count, 10), -1);
}

/* Test 7: Successfully update expense */
TEST(ExpenseTest, UpdateExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense original = createExpense(1, 150.00);
    Expense updated = createExpense(1, 300.00);

    addExpense(expenses, &count, &original);

    EXPECT_EQ(updateExpense(expenses, count, 1, &updated), STATUS_SUCCESS);
    EXPECT_DOUBLE_EQ(expenses[0].amount, 300.00);
}

/* Test 8: Delete existing expense */
TEST(ExpenseTest, DeleteExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    Expense expense = createExpense(1, 150.00);

    addExpense(expenses, &count, &expense);

    EXPECT_EQ(deleteExpense(expenses, &count, 1), STATUS_SUCCESS);
    EXPECT_EQ(count, 0);
}

/* Test 9: Reject deletion of missing expense */
TEST(ExpenseTest, DeleteMissingExpense)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;

    EXPECT_EQ(deleteExpense(expenses, &count, 10), STATUS_NOT_FOUND);
}

/* Test 10: Calculate total expenses */
TEST(ExpenseTest, CalculateTotalExpenses)
{
    Expense expenses[MAX_EXPENSES] = {};
    int count = 0;
    double total = 0.0;

    Expense first = createExpense(1, 150.00);
    Expense second = createExpense(2, 250.00);

    addExpense(expenses, &count, &first);
    addExpense(expenses, &count, &second);

    EXPECT_EQ(calculateTotalExpenses(expenses, count, &total),
              STATUS_SUCCESS);

    EXPECT_DOUBLE_EQ(total, 400.00);
}