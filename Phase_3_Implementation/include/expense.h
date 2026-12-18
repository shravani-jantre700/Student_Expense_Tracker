#ifndef EXPENSE_H
#define EXPENSE_H

#include "common.h"

/* Add a new expense */
StatusCode addExpense(
    Expense expenses[],
    int *count,
    const Expense *newExpense
);

/* Find an expense using its ID */
int findExpenseById(
    const Expense expenses[],
    int count,
    int expenseId
);

/* Update an existing expense */
StatusCode updateExpense(
    Expense expenses[],
    int count,
    int expenseId,
    const Expense *updatedExpense
);

/* Delete an expense */
StatusCode deleteExpense(
    Expense expenses[],
    int *count,
    int expenseId
);

/* Calculate total expenses */
StatusCode calculateTotalExpenses(
    const Expense expenses[],
    int count,
    double *totalAmount
);

#endif