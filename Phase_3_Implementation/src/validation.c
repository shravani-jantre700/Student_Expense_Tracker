#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#include "validation.h"

/* Validate expense amount in Rupees */
int isValidAmount(double amount)
{
    if (!isfinite(amount))
    {
        return 0;
    }

    if (amount < MIN_AMOUNT || amount > MAX_AMOUNT)
    {
        return 0;
    }

    return 1;
}

/* Validate date in YYYYMMDD format */
int isValidDate(int date)
{
    int year, month, day;
    int daysInMonth;

    year = date / 10000;
    month = (date / 100) % 100;
    day = date % 100;

    if (year < MIN_YEAR || year > MAX_YEAR)
    {
        return 0;
    }

    if (month < MIN_MONTH || month > MAX_MONTH)
    {
        return 0;
    }

    if (day < 1)
    {
        return 0;
    }

    /* Check number of days in the month */
    if (month == 2)
    {
        /* Leap year check */
        if ((year % 400 == 0) ||
            (year % 4 == 0 && year % 100 != 0))
        {
            daysInMonth = 29;
        }
        else
        {
            daysInMonth = 28;
        }
    }
    else if (month == 4 || month == 6 ||
             month == 9 || month == 11)
    {
        daysInMonth = 30;
    }
    else
    {
        daysInMonth = 31;
    }

    if (day > daysInMonth)
    {
        return 0;
    }

    return 1;
}

/* Validate expense category */
int isValidCategory(int category)
{
    return (category >= FOOD && category <= OTHER);
}

/* Validate expense description */
int isValidDescription(const char *description)
{
    size_t length;

    if (description == NULL)
    {
        return 0;
    }

    length = strlen(description);

    if (length == 0 || length > MAX_DESCRIPTION_LENGTH)
    {
        return 0;
    }

    /* Reject file delimiters and line breaks */
    if (strchr(description, '|') != NULL ||
        strchr(description, '\n') != NULL ||
        strchr(description, '\r') != NULL)
    {
        return 0;
    }

    return 1;
}