#include <stdio.h>
#include <string.h>

#include "expense.h"
#include "validation.h"

/* Add a new expense */
StatusCode addExpense(
    Expense expenses[],
    int *count,
    const Expense *newExpense)
{
    if (expenses == NULL || count == NULL || newExpense == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (*count < 0 || *count > MAX_EXPENSES)
        return STATUS_INVALID_ARGUMENT;

    if (*count == MAX_EXPENSES)
        return STATUS_CAPACITY_FULL;

    if (newExpense->expense_id <= 0 ||
        !isValidAmount(newExpense->amount) ||
        !isValidDate(newExpense->date) ||
        !isValidCategory(newExpense->category) ||
        !isValidDescription(newExpense->description))
        return STATUS_INVALID_INPUT;

    if (findExpenseById(expenses, *count,
                        newExpense->expense_id) != -1)
        return STATUS_DUPLICATE;

    expenses[*count] = *newExpense;
    (*count)++;

    return STATUS_SUCCESS;
}

/* Find an expense using its ID */
int findExpenseById(
    const Expense expenses[],
    int count,
    int expenseId)
{
    int i;

    if (expenses == NULL || count < 0 ||
        count > MAX_EXPENSES || expenseId <= 0)
        return -1;

    for (i = 0; i < count; i++)
    {
        if (expenses[i].expense_id == expenseId)
            return i;
    }

    return -1;
}

/* Update an existing expense */
StatusCode updateExpense(
    Expense expenses[],
    int count,
    int expenseId,
    const Expense *updatedExpense)
{
    int index;

    if (expenses == NULL || updatedExpense == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (count < 0 || count > MAX_EXPENSES || expenseId <= 0)
        return STATUS_INVALID_ARGUMENT;

    if (updatedExpense->expense_id != expenseId)
        return STATUS_INVALID_INPUT;

    if (!isValidAmount(updatedExpense->amount) ||
        !isValidDate(updatedExpense->date) ||
        !isValidCategory(updatedExpense->category) ||
        !isValidDescription(updatedExpense->description))
        return STATUS_INVALID_INPUT;

    index = findExpenseById(expenses, count, expenseId);

    if (index == -1)
        return STATUS_NOT_FOUND;

    expenses[index] = *updatedExpense;

    return STATUS_SUCCESS;
}

/* Delete an expense */
StatusCode deleteExpense(
    Expense expenses[],
    int *count,
    int expenseId)
{
    int index;
    int i;

    if (expenses == NULL || count == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (*count < 0 || *count > MAX_EXPENSES || expenseId <= 0)
        return STATUS_INVALID_ARGUMENT;

    index = findExpenseById(expenses, *count, expenseId);

    if (index == -1)
        return STATUS_NOT_FOUND;

    for (i = index; i < *count - 1; i++)
        expenses[i] = expenses[i + 1];

    (*count)--;

    return STATUS_SUCCESS;
}

/* Calculate total expenses in Rupees */
StatusCode calculateTotalExpenses(
    const Expense expenses[],
    int count,
    double *totalAmount)
{
    int i;
    double total = 0.0;

    if (totalAmount == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (count < 0 || count > MAX_EXPENSES)
        return STATUS_INVALID_ARGUMENT;

    if (count > 0 && expenses == NULL)
        return STATUS_INVALID_ARGUMENT;

    for (i = 0; i < count; i++)
    {
        if (!isValidAmount(expenses[i].amount))
            return STATUS_INVALID_INPUT;

        total += expenses[i].amount;
    }

    *totalAmount = total;

    return STATUS_SUCCESS;
}