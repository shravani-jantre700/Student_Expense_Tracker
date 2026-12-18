# System Architecture Diagram

## Student Personal Expense and Budget Management System

### 1. Architecture Diagram

```mermaid
flowchart TD
    U[User] --> M[Main Module<br/>main.c]

    M --> E[Expense Management Module<br/>expense.c]
    M --> V[Validation Module<br/>validation.c]
    M --> B[Budget and Report Module<br/>budget_report.c]
    M --> F[File Handling Module<br/>file_handler.c]

    F --> EF[(expenses.txt)]
    F --> BF[(budgets.txt)]

    C[Common Header<br/>common.h] -. Shared structures,<br/>constants and status codes .-> M
    C -.-> E
    C -.-> V
    C -.-> B
    C -.-> F
```

### 2. Module Description

| Module | Source File | Responsibility |
|---|---|---|
| Main Module | `main.c` | Displays the menu and coordinates application operations. |
| Expense Management | `expense.c` | Adds, searches, updates, deletes and calculates expenses. |
| Validation | `validation.c` | Validates amounts, dates, categories and descriptions. |
| Budget and Report | `budget_report.c` | Manages monthly budgets and generates expense reports. |
| File Handling | `file_handler.c` | Loads and saves expense and budget records. |
| Common Header | `common.h` | Defines shared structures, enumerations, constants and status codes. |

### 3. Data Storage

The application uses two text files:

- `expenses.txt` stores expense records.
- `budgets.txt` stores monthly budget records.

The File Handling Module is responsible for accessing these files.

### 4. Architecture Explanation

The application follows a modular architecture.

The user interacts with the Main Module through a console-based menu. The Main Module coordinates the Expense Management, Validation, Budget and Report, and File Handling modules.

The Expense Management Module performs operations on expense records. The Validation Module checks user inputs. The Budget and Report Module performs monthly budget calculations.

The File Handling Module reads and writes information in the expense and budget text files.

The common header file provides shared definitions required by the application modules.
```

Save using:

- `Ctrl + O`
- `Enter`
- `Ctrl + X`

### 3. Verify the file

Run:

```bash
ls -lh docs/architecture_diagram.md
```

GitHub supports Mermaid diagrams inside Markdown files, so the diagram can render visually when you open this file on GitHub.

---

## Step 3 – Prepare the Reflection Document

After verifying the architecture file, we will create:

`docs/project_reflection.md`

It will document:
- Challenges faced during development.
- How you solved them.
- What you learned.
- What worked well.
- Future improvements.

**Do the architecture diagram first and send me the output of:**

```bash
ls -lh docs/architecture_diagram.md
```

We will then prepare the reflection and continue with Git commits and fresh-clone verification.
