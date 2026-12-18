#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "expense.h"
#include "validation.h"
#include "file_handler.h"
#include "budget_report.h"

static Expense expenses[MAX_EXPENSES];
static Budget budgets[MAX_BUDGETS];

static int expenseCount = 0;
static int budgetCount = 0;

/* Display main menu */
void displayMainMenu(void)
{
    printf("\n========================================\n");
    printf(" STUDENT PERSONAL EXPENSE AND BUDGET\n");
    printf("          MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("1. Add Expense\n");
    printf("2. View All Expenses\n");
    printf("3. Search Expense\n");
    printf("4. Update Expense\n");
    printf("5. Delete Expense\n");
    printf("6. Set Monthly Budget\n");
    printf("7. Generate Monthly Report\n");
    printf("8. Exit\n");
    printf("========================================\n");
}

/* Display status messages */
static void displayStatus(StatusCode status)
{
    switch (status)
    {
        case STATUS_SUCCESS:
            printf("Operation completed successfully.\n");
            break;

        case STATUS_INVALID_INPUT:
            printf("Invalid input. Please try again.\n");
            break;

        case STATUS_NOT_FOUND:
            printf("Record not found.\n");
            break;

        case STATUS_DUPLICATE:
            printf("Duplicate record detected.\n");
            break;

        case STATUS_FILE_ERROR:
            printf("File operation failed.\n");
            break;

        case STATUS_CAPACITY_FULL:
            printf("Maximum record capacity reached.\n");
            break;

        case STATUS_INVALID_ARGUMENT:
            printf("Invalid function argument.\n");
            break;

        default:
            printf("An unexpected error occurred.\n");
    }
}

/* Read an integer safely */
static int readInteger(const char *message, int *value)
{
    char line[100];
    char extra;
    int result;

    printf("%s", message);

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if (sscanf(line, "%d %c", value, &extra) != 1)
        return 0;

    result = 1;
    return result;
}

/* Read a positive Rupee amount */
static int readAmount(const char *message, double *amount)
{
    char line[100];
    char extra;

    printf("%s", message);

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if (sscanf(line, "%lf %c", amount, &extra) != 1)
        return 0;

    return isValidAmount(*amount);
}

/* Read an expense description */
static int readDescription(char *description, size_t size)
{
    printf("Enter description: ");

    if (fgets(description, (int)size, stdin) == NULL)
        return 0;

    /* Reject input that does not fit in the buffer */
    if (strchr(description, '\n') == NULL &&
        !feof(stdin))
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
        return 0;
    }

    description[strcspn(description, "\n")] = '\0';

    return isValidDescription(description);
}

/* Add expense */
static void handleAddExpense(void)
{
    Expense newExpense;
    StatusCode status;

    if (!readInteger("Enter expense ID: ",
                     &newExpense.expense_id))
    {
        printf("Invalid ID.\n");
        return;
    }

    int day, month, year;

    printf("Enter date (DD-MM-YYYY): ");

    if (scanf("%2d-%2d-%4d", &day, &month, &year) != 3)
    {
    printf("Invalid date.\n");
    return;
    }

    getchar();

    newExpense.date = year * 10000 + month * 100 + day;

    if (!isValidDate(newExpense.date))
    {
    printf("Invalid date.\n");
    return;
    }

    printf("\nCategories:\n");
    printf("1.Food 2.Transport 3.Education 4.Shopping\n");
    printf("5.Entertainment 6.Bills 7.Health 8.Other\n");

    if (!readInteger("Enter category: ",
                     &newExpense.category) ||
        !isValidCategory(newExpense.category))
    {
        printf("Invalid category.\n");
        return;
    }

    if (!readAmount("Enter amount in Rupees: ",
                    &newExpense.amount))
    {
        printf("Invalid amount.\n");
        return;
    }

    if (!readDescription(newExpense.description,
                         sizeof(newExpense.description)))
    {
        printf("Invalid description.\n");
        return;
    }

    status = addExpense(expenses, &expenseCount, &newExpense);

    if (status == STATUS_SUCCESS)
    {
        status = saveExpenses(EXPENSE_FILE,
                              expenses, expenseCount);
    }

    displayStatus(status);
}

/* View all expenses */
static void handleViewExpenses(void)
{
    int i;

    if (expenseCount == 0)
    {
        printf("No expenses available.\n");
        return;
    }

    printf("\n========== ALL EXPENSES ==========\n");

    for (i = 0; i < expenseCount; i++)
    {
        printf("ID: %d | Date: %02d-%02d-%04d | Category: %d | "
       "Amount: Rs. %.2f | Description: %s\n",
       expenses[i].expense_id,
       expenses[i].date % 100,
       (expenses[i].date / 100) % 100,
       expenses[i].date / 10000,
       expenses[i].category,
       expenses[i].amount,
       expenses[i].description);
    }
}

/* Search expense */
static void handleSearchExpense(void)
{
    int id;
    int index;

    if (!readInteger("Enter expense ID to search: ", &id))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findExpenseById(expenses, expenseCount, id);

    if (index == -1)
    {
        printf("Expense not found.\n");
        return;
    }

    printf("\nExpense found:\n");
    printf("ID: %d\n", expenses[index].expense_id);
    printf("Date: %02d-%02d-%04d\n",
       expenses[index].date % 100,
       (expenses[index].date / 100) % 100,
       expenses[index].date / 10000);
    printf("Category: %d\n", expenses[index].category);
    printf("Amount: Rs. %.2f\n", expenses[index].amount);
    printf("Description: %s\n",
           expenses[index].description);
}

/* Update expense */
static void handleUpdateExpense(void)
{
    int id;
    int index;
    Expense updatedExpense;
    StatusCode status;

    if (!readInteger("Enter expense ID to update: ", &id))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findExpenseById(expenses, expenseCount, id);

    if (index == -1)
    {
        printf("Expense not found.\n");
        return;
    }

    updatedExpense.expense_id = id;

    int day, month, year;

    printf("Enter new date (DD-MM-YYYY): ");

    if (scanf("%2d-%2d-%4d", &day, &month, &year) != 3)
    {
    printf("Invalid date.\n");
    return;
    }

    getchar();

    updatedExpense.date = year * 10000 + month * 100 + day;

        if (!isValidDate(updatedExpense.date))
    {
        printf("Invalid date.\n");
    return;
    }

    if (!readInteger("Enter new category (1-8): ",
                     &updatedExpense.category) ||
        !isValidCategory(updatedExpense.category))
    {
        printf("Invalid category.\n");
        return;
    }

    if (!readAmount("Enter new amount in Rupees: ",
                    &updatedExpense.amount))
    {
        printf("Invalid amount.\n");
        return;
    }

    if (!readDescription(updatedExpense.description,
                         sizeof(updatedExpense.description)))
    {
        printf("Invalid description.\n");
        return;
    }

    status = updateExpense(expenses, expenseCount,
                           id, &updatedExpense);

    if (status == STATUS_SUCCESS)
        status = saveExpenses(EXPENSE_FILE,
                              expenses, expenseCount);

    displayStatus(status);
}

/* Delete expense */
static void handleDeleteExpense(void)
{
    int id;
    StatusCode status;

    if (!readInteger("Enter expense ID to delete: ", &id))
    {
        printf("Invalid ID.\n");
        return;
    }

    status = deleteExpense(expenses, &expenseCount, id);

    if (status == STATUS_SUCCESS)
        status = saveExpenses(EXPENSE_FILE,
                              expenses, expenseCount);

    displayStatus(status);
}

/* Set monthly budget */
static void handleSetBudget(void)
{
    int month, year;
    double amount;
    StatusCode status;

    if (!readInteger("Enter month (1-12): ", &month) ||
        !readInteger("Enter year: ", &year))
    {
        printf("Invalid month or year.\n");
        return;
    }

    if (!readAmount("Enter monthly budget in Rupees: ",
                    &amount))
    {
        printf("Invalid budget amount.\n");
        return;
    }

    status = setMonthlyBudget(budgets, &budgetCount,
                              month, year, amount);

    if (status == STATUS_SUCCESS)
        status = saveBudgets(BUDGET_FILE,
                             budgets, budgetCount);

    displayStatus(status);
}

/* Generate monthly report */
static void handleMonthlyReport(void)
{
    int month, year;
    StatusCode status;

    if (!readInteger("Enter month (1-12): ", &month) ||
        !readInteger("Enter year: ", &year))
    {
        printf("Invalid month or year.\n");
        return;
    }

    status = generateMonthlyReport(
        expenses, expenseCount,
        budgets, budgetCount,
        month, year
    );

    displayStatus(status);
}

/* Main application */
int main(void)
{
    int choice;
    StatusCode expenseStatus;
    StatusCode budgetStatus;

    expenseStatus = loadExpenses(EXPENSE_FILE,
                                 expenses, &expenseCount);

    budgetStatus = loadBudgets(BUDGET_FILE,
                               budgets, &budgetCount);

    if (expenseStatus != STATUS_SUCCESS ||
        budgetStatus != STATUS_SUCCESS)
    {
        printf("Error loading data. Please check data files.\n");
        return EXIT_FAILURE;
    }

    printf("\nWelcome to Student Expense Tracker!\n");

    do
    {
        displayMainMenu();

        if (!readInteger("Enter your choice: ", &choice))
        {
            printf("Invalid menu choice.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                handleAddExpense();
                break;

            case 2:
                handleViewExpenses();
                break;

            case 3:
                handleSearchExpense();
                break;

            case 4:
                handleUpdateExpense();
                break;

            case 5:
                handleDeleteExpense();
                break;

            case 6:
                handleSetBudget();
                break;

            case 7:
                handleMonthlyReport();
                break;

            case 8:
                printf("Thank you for using Expense Tracker!\n");
                break;

            default:
                printf("Invalid choice. Select 1 to 8.\n");
        }

    } while (choice != 8);

    return EXIT_SUCCESS;
}