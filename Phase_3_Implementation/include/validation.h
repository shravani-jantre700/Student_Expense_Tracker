#ifndef VALIDATION_H
#define VALIDATION_H

#include "common.h"

/* Validate expense amount in Rupees */
int isValidAmount(double amount);

/* Validate date in YYYYMMDD format */
int isValidDate(int date);

/* Validate expense category */
int isValidCategory(int category);

/* Validate expense description */
int isValidDescription(const char *description);

#endif