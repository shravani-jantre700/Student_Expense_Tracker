Student Personal Expense and Budget Management System

1. Project Information

Particular| Details
Project Title| Student Personal Expense and Budget Management System
Student Name| Shravani Sachin Jantre
Roll Number| 38
Division| 1
Programming Language| C
Operating System| Ubuntu Linux
Currency| Indian Rupees (₹)

2. Introduction

The Student Personal Expense and Budget Management System is a menu-driven application developed using the C programming language.

The application helps students maintain their daily expense records, manage monthly budgets, and monitor their spending habits.

It uses modular programming, structures, functions, file handling, input validation, error handling, and unit testing to provide a systematic approach to personal expense management.

3. Problem Statement

Students often find it difficult to maintain daily expense records and monitor their monthly spending. Manual expense tracking can lead to errors and difficulty in calculating total expenses.

This project provides a simple computerized solution to record expenses, manage budgets, and generate monthly reports.

4. Objectives

- To maintain daily personal expense records.
- To add, view, search, update, and delete expenses.
- To validate user inputs and prevent invalid records.
- To store and retrieve records using file handling.
- To set monthly budgets.
- To calculate monthly expenses.
- To calculate remaining budget.
- To identify overspending.
- To generate monthly expense reports.

5. Features

1. Add Expense
2. View All Expenses
3. Search Expense
4. Update Expense
5. Delete Expense
6. Set Monthly Budget
7. Generate Monthly Report
8. Exit Application

6. Expense Categories

The application supports the following categories:

1. Food
2. Transport
3. Education
4. Shopping
5. Entertainment
6. Bills
7. Health
8. Other

7. Software Architecture and Modules

The project follows a modular programming approach. The application is divided into the following modules:

Module| Responsibility
Main Module| Displays the menu and controls application execution.
Expense Management| Adds, searches, updates, deletes, and calculates expenses.
Validation| Validates amounts, dates, categories, and descriptions.
File Handling| Loads and saves expense and budget records.
Budget and Report| Manages monthly budgets and generates reports.

8. Technologies and Tools Used

- C Programming Language
- GCC Compiler
- GNU Make
- G++ Compiler
- Google Test (GTest)
- Ubuntu Linux
- Visual Studio Code
- Git and GitHub for version control and repository hosting

9. Project Directory Structure

Phase_3_Implementation/
├── src/
│   ├── main.c
│   ├── expense.c
│   ├── validation.c
│   ├── file_handler.c
│   └── budget_report.c
│
├── include/
│   ├── common.h
│   ├── expense.h
│   ├── validation.h
│   ├── file_handler.h
│   └── budget_report.h
│
├── tests/
│   ├── test_expense.cpp
│   ├── test_validation.cpp
│   └── test_budget_report.cpp
│
├── data/
│   ├── expenses.txt
│   └── budgets.txt
│
├── docs/
├── Makefile
└── README.md

10. Software Requirements

- Ubuntu Linux
- GCC compiler
- G++ compiler
- GNU Make
- Google Test library

11. Installation and Setup

Install the required development tools on Ubuntu:

sudo apt update
sudo apt install build-essential git libgtest-dev

Navigate to the project directory:

cd ~/Desktop/Student_Expense_Tracker/Phase_3_Implementation

12. Compilation and Execution

Compile the application:

make all

Run the application:

make run

Remove generated object files and executables:

make clean

13. Input Validation

The application performs input validation to maintain data accuracy.

Validation includes:

- Checking that expense amounts are within the permitted range.
- Rejecting zero and negative amounts.
- Checking valid calendar dates.
- Validating expense categories.
- Checking description length and invalid characters.
- Preventing duplicate expense IDs.

14. File Handling

The application uses text files to store records permanently.

Data files:

- "data/expenses.txt" – Stores expense records.
- "data/budgets.txt" – Stores monthly budget records.

The application loads existing records when required and saves changes to the corresponding files.

All monetary amounts are handled directly in Indian Rupees (₹), without conversion into paise.

15. Error Handling

The application handles errors such as:

- Invalid user input.
- Duplicate expense IDs.
- Invalid expense details.
- Missing expense records.
- Invalid budget values.
- File access and file operation errors.

Appropriate status messages are displayed to the user.

16. Unit Testing Using Google Test

Google Test is used to test important application functions.

The project contains three test files:

Test File| Number of Tests
test_expense.cpp| 10
test_validation.cpp| 18
test_budget_report.cpp| 10
Total| 38

The tests cover valid inputs, invalid inputs, boundary conditions, expense operations, validation, and budget calculations.

Run the tests using:

make test

Testing Result: All 38 test cases passed during project verification.

17. Makefile Targets

The Makefile provides the following targets:

Command| Purpose
"make all"| Compiles the application.
"make run"| Builds and executes the application.
"make test"| Compiles and runs Google Test cases.
"make clean"| Removes generated build files.

18. Conclusion

The Student Personal Expense and Budget Management System provides a simple solution for students to record expenses, manage monthly budgets, and monitor their spending.

The project demonstrates the practical implementation of C programming concepts, including modular programming, structures, functions, file handling, input validation, error handling, Makefile automation, and unit testing using Google Test.