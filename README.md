# C Expense Tracker

A command-line Expense Tracker built using C that allows users to manage personal expenses through a modular, file-based application.

## Overview

The C Expense Tracker provides a simple way to record, manage, search, and analyze expenses. It uses structures and file handling to store expense records persistently, allowing data to remain available even after the application is closed.

The project is organized into multiple source and header files to maintain modularity and make the code easier to understand and maintain.

## Features

- **Add Expenses:** Record expenses with an ID, description, category, amount, and date.
- **Display Expenses:** View all recorded expenses.
- **Search Expenses:** Find expenses using their unique Expense ID.
- **Edit Expenses:** Modify existing expense records.
- **Delete Expenses:** Delete individual expenses or all records with confirmation.
- **Total Expenses:** Calculate the total amount spent.
- **Category Summary:** View expense counts and spending totals grouped by category.
- **Monthly Summary:** Analyze spending grouped by month and year.
- **Data Persistence:** Store expense records in a text file.
- **Data Initialization:** Initialize the expense data file when required.

## Technologies Used

- C Programming Language
- Standard C Library
- Structures
- Functions and Modular Programming
- File Handling
- Git
- GitHub

## Project Structure

```text
Expense-Tracker/
│
├── main.c
├── expenses.c
├── expenses.h
├── file.c
├── file.h
├── .gitignore
└── README.md
```

## Data Storage

Expense records are stored locally in `expenses.txt`.

Each expense contains:

- Expense ID
- Description
- Category
- Amount
- Date (DD-MM-YYYY)

The application uses file handling to read, write, update, and delete expense records.

## Compilation and Execution

### Prerequisites

- GCC Compiler
- Windows PowerShell, Command Prompt, or a compatible terminal

### Compile

```bash
gcc main.c expenses.c file.c -o expense_tracker.exe
```

### Run on Windows

```powershell
.\expense_tracker.exe
```

## Application Workflow

1. Initialize the expense data file.
2. Select an operation from the main menu.
3. Add, view, search, edit, or delete expenses.
4. Generate total, category-wise, and monthly summaries.
5. Exit the application while retaining stored expense data.

## Learning Outcomes

Through this project, I practised:

- Writing modular C programs.
- Working with structures.
- Implementing file handling for persistent storage.
- Managing records using CRUD operations.
- Validating user input.
- Organizing code using header and source files.
- Using Git and GitHub for version control.

## Future Improvements

- Date validation and improved input handling.
- Export expense reports.
- Budget tracking.
- Improved reporting and data visualization.
- More advanced expense analytics.

## Author

Developed as a personal project to strengthen C programming, problem-solving, modular programming, and file-handling skills.