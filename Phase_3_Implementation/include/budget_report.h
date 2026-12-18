#ifndef BUDGET_REPORT_H
#define BUDGET_REPORT_H

#include "common.h"

/* Set or update monthly budget */
StatusCode setMonthlyBudget(
    Budget budgets[],
    int *count,
    int month,
    int year,
    double budgetAmount
);

/* Calculate expenses for a particular month */
StatusCode calculateMonthlyExpenses(
    const Expense expenses[],
    int expenseCount,
    int month,
    int year,
    double *totalAmount
);

/* Calculate remaining monthly budget */
StatusCode calculateRemainingBudget(
    double budgetAmount,
    double expenseAmount,
    double *remainingAmount
);

/* Generate monthly expense report */
StatusCode generateMonthlyReport(
    const Expense expenses[],
    int expenseCount,
    const Budget budgets[],
    int budgetCount,
    int month,
    int year
);

#endif