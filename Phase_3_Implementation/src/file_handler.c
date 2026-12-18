#include <stdio.h>
#include <string.h>

#include "file_handler.h"
#include "validation.h"
#include "expense.h"

/* Load expense records from file */
StatusCode loadExpenses(const char *filename, Expense expenses[], int *count)
{
    FILE *file;
    Expense temp[MAX_EXPENSES];
    int tempCount = 0;
    char line[256];
    int id, date, category, consumed;
    double amount;
    char description[DESCRIPTION_BUFFER_SIZE];

    if (filename == NULL || expenses == NULL || count == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (*count != 0)
        return STATUS_INVALID_ARGUMENT;

    file = fopen(filename, "r");

    if (file == NULL)
        return STATUS_SUCCESS;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0')
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        consumed = 0;

        if (sscanf(line, "%d|%d|%d|%lf|%50[^|]%n",
                   &id, &date, &category, &amount,
                   description, &consumed) != 5 ||
            line[consumed] != '\0')
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        if (tempCount >= MAX_EXPENSES)
        {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (id <= 0 ||
            !isValidDate(date) ||
            !isValidCategory(category) ||
            !isValidAmount(amount) ||
            !isValidDescription(description))
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        if (findExpenseById(temp, tempCount, id) != -1)
        {
            fclose(file);
            return STATUS_DUPLICATE;
        }

        temp[tempCount].expense_id = id;
        temp[tempCount].date = date;
        temp[tempCount].category = category;
        temp[tempCount].amount = amount;

        strcpy(temp[tempCount].description, description);

        tempCount++;
    }

    if (ferror(file))
    {
        fclose(file);
        return STATUS_FILE_ERROR;
    }

    if (fclose(file) != 0)
        return STATUS_FILE_ERROR;

    memcpy(expenses, temp, tempCount * sizeof(Expense));
    *count = tempCount;

    return STATUS_SUCCESS;
}


/* Save expense records to file */
StatusCode saveExpenses(const char *filename,
                        const Expense expenses[], int count)
{
    FILE *file;
    int i, j;

    if (filename == NULL || count < 0 || count > MAX_EXPENSES)
        return STATUS_INVALID_ARGUMENT;

    if (count > 0 && expenses == NULL)
        return STATUS_INVALID_ARGUMENT;

    for (i = 0; i < count; i++)
    {
        if (expenses[i].expense_id <= 0 ||
            !isValidDate(expenses[i].date) ||
            !isValidCategory(expenses[i].category) ||
            !isValidAmount(expenses[i].amount) ||
            !isValidDescription(expenses[i].description))
            return STATUS_INVALID_INPUT;

        for (j = i + 1; j < count; j++)
        {
            if (expenses[i].expense_id == expenses[j].expense_id)
                return STATUS_DUPLICATE;
        }
    }

    file = fopen(filename, "w");

    if (file == NULL)
        return STATUS_FILE_ERROR;

    for (i = 0; i < count; i++)
    {
        if (fprintf(file, "%d|%d|%d|%.2f|%s\n",
                    expenses[i].expense_id,
                    expenses[i].date,
                    expenses[i].category,
                    expenses[i].amount,
                    expenses[i].description) < 0)
        {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    if (fclose(file) != 0)
        return STATUS_FILE_ERROR;

    return STATUS_SUCCESS;
}


/* Load monthly budget records from file */
StatusCode loadBudgets(const char *filename, Budget budgets[], int *count)
{
    FILE *file;
    Budget temp[MAX_BUDGETS];
    int tempCount = 0;
    int month, year, consumed;
    int i;
    double amount;
    char line[256];

    if (filename == NULL || budgets == NULL || count == NULL)
        return STATUS_INVALID_ARGUMENT;

    if (*count != 0)
        return STATUS_INVALID_ARGUMENT;

    file = fopen(filename, "r");

    if (file == NULL)
        return STATUS_SUCCESS;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0')
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        consumed = 0;

        if (sscanf(line, "%d|%d|%lf%n",
                   &month, &year, &amount, &consumed) != 3 ||
            line[consumed] != '\0')
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        if (tempCount >= MAX_BUDGETS)
        {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (month < MIN_MONTH || month > MAX_MONTH ||
            year < MIN_YEAR || year > MAX_YEAR ||
            !isValidAmount(amount))
        {
            fclose(file);
            return STATUS_INVALID_INPUT;
        }

        for (i = 0; i < tempCount; i++)
        {
            if (temp[i].month == month && temp[i].year == year)
            {
                fclose(file);
                return STATUS_DUPLICATE;
            }
        }

        temp[tempCount].month = month;
        temp[tempCount].year = year;
        temp[tempCount].budget_amount = amount;

        tempCount++;
    }

    if (ferror(file))
    {
        fclose(file);
        return STATUS_FILE_ERROR;
    }

    if (fclose(file) != 0)
        return STATUS_FILE_ERROR;

    memcpy(budgets, temp, tempCount * sizeof(Budget));
    *count = tempCount;

    return STATUS_SUCCESS;
}


/* Save monthly budget records to file */
StatusCode saveBudgets(const char *filename,
                       const Budget budgets[], int count)
{
    FILE *file;
    int i, j;

    if (filename == NULL || count < 0 || count > MAX_BUDGETS)
        return STATUS_INVALID_ARGUMENT;

    if (count > 0 && budgets == NULL)
        return STATUS_INVALID_ARGUMENT;

    for (i = 0; i < count; i++)
    {
        if (budgets[i].month < MIN_MONTH ||
            budgets[i].month > MAX_MONTH ||
            budgets[i].year < MIN_YEAR ||
            budgets[i].year > MAX_YEAR ||
            !isValidAmount(budgets[i].budget_amount))
            return STATUS_INVALID_INPUT;

        for (j = i + 1; j < count; j++)
        {
            if (budgets[i].month == budgets[j].month &&
                budgets[i].year == budgets[j].year)
                return STATUS_DUPLICATE;
        }
    }

    file = fopen(filename, "w");

    if (file == NULL)
        return STATUS_FILE_ERROR;

    for (i = 0; i < count; i++)
    {
        if (fprintf(file, "%d|%d|%.2f\n",
                    budgets[i].month,
                    budgets[i].year,
                    budgets[i].budget_amount) < 0)
        {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    if (fclose(file) != 0)
        return STATUS_FILE_ERROR;

    return STATUS_SUCCESS;
}