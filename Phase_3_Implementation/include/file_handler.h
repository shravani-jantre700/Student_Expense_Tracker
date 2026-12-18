#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "common.h"

/* File names */
#define EXPENSE_FILE "data/expenses.txt"
#define BUDGET_FILE "data/budgets.txt"

/* Load expense records */
StatusCode loadExpenses(
    const char *filename,
    Expense expenses[],
    int *count
);

/* Save expense records */
StatusCode saveExpenses(
    const char *filename,
    const Expense expenses[],
    int count
);

/* Load monthly budgets */
StatusCode loadBudgets(
    const char *filename,
    Budget budgets[],
    int *count
);

/* Save monthly budgets */
StatusCode saveBudgets(
    const char *filename,
    const Budget budgets[],
    int count
);

#endif
