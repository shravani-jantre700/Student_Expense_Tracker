#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>

/* Project limits */
#define MAX_EXPENSES 500
#define MAX_BUDGETS 60

#define MAX_DESCRIPTION_LENGTH 50
#define DESCRIPTION_BUFFER_SIZE 51

#define MIN_AMOUNT 0.01
#define MAX_AMOUNT 1000000000.00

#define MIN_MONTH 1
#define MAX_MONTH 12

#define MIN_YEAR 2000
#define MAX_YEAR 9999

/* Expense categories */
typedef enum {
    FOOD = 1,
    TRANSPORT,
    EDUCATION,
    SHOPPING,
    ENTERTAINMENT,
    BILLS,
    HEALTH,
    OTHER
} ExpenseCategory;

/* Function status codes */
typedef enum {
    STATUS_SUCCESS = 0,
    STATUS_INVALID_INPUT,
    STATUS_NOT_FOUND,
    STATUS_DUPLICATE,
    STATUS_FILE_ERROR,
    STATUS_CAPACITY_FULL,
    STATUS_INVALID_ARGUMENT,
    STATUS_OVERFLOW
} StatusCode;

/* Expense information */
typedef struct {
    int expense_id;
    int date;               /* YYYYMMDD */
    int category;
    double amount;          /* Amount in Indian Rupees */
    char description[DESCRIPTION_BUFFER_SIZE];
} Expense;

/* Monthly budget information */
typedef struct {
    int month;
    int year;
    double budget_amount;   /* Amount in Indian Rupees */
} Budget;

#endif