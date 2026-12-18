# Student Personal Expense and Budget Management System

## 1. Project Information

| Particular | Details |
|---|---|
| Project Title | Student Personal Expense and Budget Management System |
| Student Name | Shravani Sachin Jantre |
| Roll Number | 38 |
| Division | 1 |
| Branch | Electronics and Telecommunication Engineering (ENTC) |
| Programming Language | C |
| Operating System | Ubuntu Linux |
| Compiler | GCC |
| Version Control | Git |
| Repository Hosting | GitHub |

**GitHub Repository:**  
https://github.com/shravani-jantre700/Student_Expense_Tracker

## 2. Introduction

The Student Personal Expense and Budget Management System is a menu-driven console application developed using the C programming language.

It helps students record and manage daily expenses, maintain monthly budgets and generate monthly expense reports.

The application stores expense and budget information in text files so that records remain available after the application is closed.

The project uses modular programming, structures, arrays, functions, pointers, file handling, input validation, Makefile and Google Test.

## 3. Problem Statement

Students spend money on food, transportation, education, shopping, bills and other daily activities. Maintaining these expenses manually can lead to missing records and calculation errors.

This application provides a simple offline solution to record expenses, monitor monthly spending and compare expenses with a planned budget.

## 4. Project Objectives

- Record daily expenses.
- View all saved expenses.
- Search expenses using their IDs.
- Update and delete expense records.
- Set monthly budgets.
- Calculate monthly expenses.
- Display remaining budget or overspending.
- Store and retrieve records using text files.
- Validate user input and handle errors.

## 5. Features

The application provides eight menu options:

1. Add Expense
2. View All Expenses
3. Search Expense
4. Update Expense
5. Delete Expense
6. Set Monthly Budget
7. Generate Monthly Report
8. Exit

### Expense Categories

- Food
- Transport
- Education
- Shopping
- Entertainment
- Bills
- Health
- Other

### Currency

The application uses Indian Rupees (₹).

## 6. Project Structure

```text
Student_Expense_Tracker/
│
├── Phase_1_Proposal/
│   └── Phase1_project_proposal.docx
│
├── Phase_2_Design/
│   └── Phase2_Detail_software_design.docx
│
├── Phase_3_Implementation/
│   │
│   ├── src/
│   │   ├── main.c
│   │   ├── expense.c
│   │   ├── validation.c
│   │   ├── file_handler.c
│   │   └── budget_report.c
│   │
│   ├── include/
│   │   ├── common.h
│   │   ├── expense.h
│   │   ├── validation.h
│   │   ├── file_handler.h
│   │   └── budget_report.h
│   │
│   ├── tests/
│   │   ├── test_expense.cpp
│   │   ├── test_validation.cpp
│   │   └── test_budget_report.cpp
│   │
│   ├── data/
│   │   ├── expenses.txt
│   │   └── budgets.txt
│   │
│   ├── Makefile
│   ├── README.md
│   └── .gitignore
│
├── README.md
└── .gitignore
```

## 7. Software Requirements

| Component | Requirement |
|---|---|
| Operating System | Ubuntu Linux |
| C Compiler | GCC |
| C++ Compiler | G++ |
| Build Tool | GNU Make |
| Testing Framework | Google Test |
| Version Control | Git |
| Programming Language | C |
| Test Language | C++ |

## 8. Installation and Setup

Install the required development tools on Ubuntu:

```bash
sudo apt update
sudo apt install build-essential gcc g++ make cmake git libgtest-dev
```

Check the installed tools:

```bash
gcc --version
g++ --version
make --version
git --version
```

## 9. Compilation and Execution

Open the terminal and navigate to the implementation folder:

```bash
cd Phase_3_Implementation
```

### Compile the Application

```bash
make all
```

### Run the Application

```bash
make run
```

### Run Unit Tests

```bash
make test
```

### Clean Generated Files

```bash
make clean
```

## 10. Makefile Targets

| Command | Description |
|---|---|
| `make all` | Compiles the application. |
| `make run` | Builds and executes the application. |
| `make test` | Compiles and runs Google Test cases. |
| `make clean` | Removes generated object files, dependency files and executables. |

The Makefile uses compiler warning options such as `-Wall`, `-Wextra` and `-Wpedantic`.

## 11. Unit Testing

Google Test is used to test important functions of the C application through C++ test files.

### Test Files

- `test_expense.cpp`
- `test_validation.cpp`
- `test_budget_report.cpp`

### Recorded Test Results

| Test File | Number of Tests |
|---|---:|
| Expense Tests | 10 |
| Validation Tests | 18 |
| Budget and Report Tests | 10 |
| **Total** | **38** |

The previously recorded test execution completed successfully with 38 passing tests.

To execute the tests again:

```bash
cd Phase_3_Implementation
make test
```

## 12. Data Storage

The application uses two text files:

- `data/expenses.txt` – Stores expense records.
- `data/budgets.txt` – Stores monthly budget records.

The File Handling Module loads stored records when the application starts and saves updated records when changes are made.

## 13. Input Validation and Error Handling

The application validates:

- Expense IDs.
- Expense amounts.
- Dates.
- Expense categories.
- Expense descriptions.
- Monthly budget details.

It also handles missing records, duplicate IDs, invalid inputs, file errors and record capacity limits.

## 14. C Programming Concepts Used

- Variables and data types.
- Operators.
- Conditional statements.
- Loops.
- Functions.
- Arrays.
- Structures.
- Enumerations.
- Strings.
- Pointers.
- File handling.
- Header files.
- Modular programming.

## 15. Project Development Phases

| Phase | Description |
|---|---|
| Phase 1 | Project Proposal |
| Phase 2 | Detailed Software Design |
| Phase 3 | Implementation and Unit Testing |
| Phase 4 | Documentation, GitHub Publication, Verification and Demonstration |

## 16. Future Enhancements

- Graphical user interface.
- Expense-category-wise analysis.
- Monthly and yearly graphical reports.
- CSV export.
- Multiple user accounts.
- Additional budget analysis features.

## 17. Conclusion

The Student Personal Expense and Budget Management System provides a simple solution for managing personal expenses and monthly budgets.

The project demonstrates practical applications of C programming, modular software development, file handling, input validation, automated compilation, unit testing and version control.

It provides an opportunity to apply programming fundamentals and software engineering concepts to a real-world problem.
