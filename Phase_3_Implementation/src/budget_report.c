#include <stdio.h>
#include <math.h>

#include "budget_report.h"
#include "validation.h"

/* Set or update monthly budget */
StatusCode setMonthlyBudget(
    Budget budgets[],
    int *count,
    int month,
    int year,
    double budgetAmount)
{
    int i;

    if (budgets == NULL || count == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (*count < 0 || *count > MAX_BUDGETS)
        return STATUS_INVALID_ARGUMENT;

    if (month < MIN_MONTH || month > MAX_MONTH ||
        year < MIN_YEAR || year > MAX_YEAR ||
        !isValidAmount(budgetAmount))
        return STATUS_INVALID_INPUT;

    /* Update existing monthly budget */
    for (i = 0; i < *count; i++)
    {
        if (budgets[i].month == month &&
            budgets[i].year == year)
        {
            budgets[i].budget_amount = budgetAmount;
            return STATUS_SUCCESS;
        }
    }

    if (*count == MAX_BUDGETS)
        return STATUS_CAPACITY_FULL;

    budgets[*count].month = month;
    budgets[*count].year = year;
    budgets[*count].budget_amount = budgetAmount;

    (*count)++;

    return STATUS_SUCCESS;
}

/* Calculate expenses for a particular month */
StatusCode calculateMonthlyExpenses(
    const Expense expenses[],
    int expenseCount,
    int month,
    int year,
    double *totalAmount)
{
    int i;
    int expenseMonth;
    int expenseYear;
    double total = 0.0;

    if (totalAmount == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (expenseCount < 0 || expenseCount > MAX_EXPENSES)
        return STATUS_INVALID_ARGUMENT;

    if (expenseCount > 0 && expenses == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (month < MIN_MONTH || month > MAX_MONTH ||
        year < MIN_YEAR || year > MAX_YEAR)
        return STATUS_INVALID_INPUT;

    for (i = 0; i < expenseCount; i++)
    {
        if (!isValidDate(expenses[i].date) ||
            !isValidAmount(expenses[i].amount))
            return STATUS_INVALID_INPUT;

        expenseMonth = (expenses[i].date / 100) % 100;
        expenseYear = expenses[i].date / 10000;

        if (expenseMonth == month && expenseYear == year)
        {
            total += expenses[i].amount;
        }
    }

    *totalAmount = total;

    return STATUS_SUCCESS;
}

/* Calculate remaining monthly budget */
StatusCode calculateRemainingBudget(
    double budgetAmount,
    double expenseAmount,
    double *remainingAmount)
{
    if (remainingAmount == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (!isValidAmount(budgetAmount) ||
        !isfinite(expenseAmount) || expenseAmount < 0.0)
        return STATUS_INVALID_INPUT;

    *remainingAmount = budgetAmount - expenseAmount;

    return STATUS_SUCCESS;
}

/* Generate monthly expense report */
StatusCode generateMonthlyReport(
    const Expense expenses[],
    int expenseCount,
    const Budget budgets[],
    int budgetCount,
    int month,
    int year)
{
    int i;
    int found = 0;
    double totalExpenses = 0.0;
    double remainingBudget;
    double budgetAmount = 0.0;

    if (budgetCount < 0 || budgetCount > MAX_BUDGETS ||
        (budgetCount > 0 && budgets == NULL))
        return STATUS_INVALID_ARGUMENT;

    if (month < MIN_MONTH || month > MAX_MONTH ||
        year < MIN_YEAR || year > MAX_YEAR)
        return STATUS_INVALID_INPUT;

    for (i = 0; i < budgetCount; i++)
    {
        if (budgets[i].month == month &&
            budgets[i].year == year)
        {
            budgetAmount = budgets[i].budget_amount;
            found = 1;
            break;
        }
    }

    if (!found)
        return STATUS_NOT_FOUND;

    StatusCode result = calculateMonthlyExpenses(
        expenses,
        expenseCount,
        month,
        year,
        &totalExpenses
    );

    if (result != STATUS_SUCCESS)
        return result;

    result = calculateRemainingBudget(
        budgetAmount,
        totalExpenses,
        &remainingBudget
    );

    if (result != STATUS_SUCCESS)
        return result;

    printf("\n========== MONTHLY EXPENSE REPORT ==========\n");
    printf("Month              : %02d\n", month);
    printf("Year               : %d\n", year);
    printf("Monthly Budget     : Rs. %.2f\n", budgetAmount);
    printf("Total Expenses     : Rs. %.2f\n", totalExpenses);

    if (remainingBudget >= 0.0)
    {
        printf("Remaining Budget   : Rs. %.2f\n",
               remainingBudget);
    }
    else
    {
        printf("Budget Exceeded By : Rs. %.2f\n",
               -remainingBudget);
    }

    printf("============================================\n");

    return STATUS_SUCCESS;
}