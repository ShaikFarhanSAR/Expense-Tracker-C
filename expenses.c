#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <math.h>
#include <ctype.h>
#include "expenses.h"

static int readLine(char str[], int size);

static int readInteger(int *value);

static int readAmount(float *amount);


void addExpense(void) {
    
    struct Expense e;
    int n;

    printf("\n---------- ADDING EXPENSE ------------");
    printf("\nHow many expense(s) do you want to add: ");

    scanf("%d", &n);
    getchar();

    if (n <= 0) {
        printf("\nInvalid number of expenses.");
        return;
    }

    FILE *fp;
    fp = fopen("expenses.txt", "a");

    if (fp == NULL) {
        printf("\nFile opening error!");
        return;
    }

    for (int i = 0; i < n; i++) {

        printf("\nEnter details of expense %d:-", i + 1);

        printf("\nEnter Expense ID: ");
        scanf("%d", &e.ExpID);
        getchar();

        printf("Enter description: ");
        fgets(e.description, sizeof(e.description), stdin);
        e.description[strcspn(e.description, "\n")] = '\0';

        printf("Enter category: ");
        fgets(e.category, sizeof(e.category), stdin);
        e.category[strcspn(e.category, "\n")] = '\0';

        printf("Enter amount: ");
        scanf("%f", &e.amount);
        getchar();

        printf("Enter date: ");
        fgets(e.date, sizeof(e.date), stdin);
        e.date[strcspn(e.date, "\n")] = '\0';

        fprintf(fp,
                "Expense ID: %d\n"
                "Description: %s\n"
                "Category: %s\n"
                "Amount: %.2f\n"
                "Date: %s\n"
                "-----------------------------\n",
                e.ExpID,
                e.description,
                e.category,
                e.amount,
                e.date);

    }

    fclose(fp);

    printf("\n%d expense(s) added successfully!", n);
}

void displayExpense(void) {
    FILE *fp;
    fp=fopen("expenses.txt","r");
    if(fp==NULL) {
        printf("\nFile doesn't exist or file couldn't open!!");
        return;
    }
    if(fgetc(fp)==EOF) {
        printf("\nFile is empty, No records found!!");
        fclose(fp);
        return;
    }
    rewind(fp);
    int count=0;
    char check[]="-----------------------------";
    char str[256];
    while(fgets(str,sizeof(str),fp)!=NULL) {
        if(strstr(str,check)!=NULL) {
            count++;
        }
    }
    fclose(fp);
    printf("\nTotal expense records found=%d",count);
    printf("\n\n========PRINTING EXPENSES========");
    fp=fopen("expenses.txt","r");
    if(fp==NULL) {
        printf("\nError opening file...!!");
        printf("\nProgram terminated");
        return;
    }
    while(fgets(str,sizeof(str),fp)!=NULL) {
        printf("\n%s",str);
    }
    fclose(fp);
    return;
}

void searchExpense(void) {
    FILE *fp;

    fp = fopen("expenses.txt", "r");

    if(fp == NULL) {
        printf("\nCouldn't open File or File doesn't exist...!!!");
        return;
    }

    if(fgetc(fp) == EOF) {
        printf("\nFile is empty, nothing to search...!!!");
        fclose(fp);
        return;
    }

    rewind(fp);

    int target, id, found = 0;

    printf("\nEnter expense ID to search: ");
    scanf("%d", &target);

    char line[256];

    while(fgets(line, sizeof(line), fp) != NULL) {

        if(sscanf(line, "Expense ID: %d", &id) == 1) {

            if(id == target) {
                found = 1;
                break;
            }
        }
    }

    if(found) {
        printf("\nExpense with Expense ID %d Found!!!", target);
        printf("\n========EXPENSE DETAILS==========");

        printf("\n%s", line);

        for(int i = 0; i < 5; i++) {
            if(fgets(line, sizeof(line), fp) != NULL) {
                printf("%s", line);
            }
            else {
                break;
            }
        }
    }
    else {
        printf("\nExpense with Expense ID %d not found...!!!", target);
    }

    fclose(fp);
    return;
}

void editExpense(void) {

    FILE *fp, *temp;

    fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nError opening file or file doesn't exist...!!!");
        return;
    }

    if (fgetc(fp) == EOF) {
        printf("\nFile is Empty...!!!");
        fclose(fp);
        return;
    }

    rewind(fp);

    int target, found = 0, edited = 0;
    int choice, scanResult;
    int readError = 0, writeError = 0;

    struct Expense expense, updated;

    printf("\nEnter Expense ID to edit: ");

    if (!readInteger(&target)) {
        printf("\nInvalid Expense ID...!!!");
        fclose(fp);
        return;
    }

    temp = fopen("expenses.tmp", "w");

    if (temp == NULL) {
        printf("\nError creating temporary file...!!!");
        fclose(fp);
        return;
    }

    while ((scanResult = fscanf(fp,
        "Expense ID: %d\n"
        "Description: %99[^\n]\n"
        "Category: %49[^\n]\n"
        "Amount: %f\n"
        "Date: %10[^\n]\n"
        "-----------------------------\n",
        &expense.ExpID,
        expense.description,
        expense.category,
        &expense.amount,
        expense.date)) == 5) {

        if (expense.ExpID == target && !found) {

            found = 1;

            printf("\nMatching record found:-");
            printf("\nExpense ID: %d", expense.ExpID);
            printf("\nDescription: %s", expense.description);
            printf("\nCategory: %s", expense.category);
            printf("\nAmount: %.2f", expense.amount);
            printf("\nDate: %s\n", expense.date);

            printf("\n========= EDIT EXPENSE =========\n");
            printf("1. Edit Description\n");
            printf("2. Edit Category\n");
            printf("3. Edit Amount\n");
            printf("4. Edit Date\n");
            printf("5. Edit All Fields\n");
            printf("6. Cancel\n");

            printf("Enter your choice: ");

            if (!readInteger(&choice) || choice > 6) {
                printf("\nInvalid choice...!!!");
                choice = 0;
            }

            // Work on a copy so invalid input
            // cannot partially modify the original record.
            updated = expense;

            switch (choice) {

                case 1:
                    printf("\nEnter new description: ");

                    if (readLine(updated.description,
                                 sizeof(updated.description))) {
                        edited = 1;
                    }
                    else {
                        printf("\nInvalid description...!!!");
                    }
                    break;

                case 2:
                    printf("\nEnter new category: ");

                    if (readLine(updated.category,
                                 sizeof(updated.category))) {
                        edited = 1;
                    }
                    else {
                        printf("\nInvalid category...!!!");
                    }
                    break;

                case 3:
                    printf("\nEnter new amount: ");

                    if (readAmount(&updated.amount)) {
                        edited = 1;
                    }
                    else {
                        printf("\nInvalid amount...!!!");
                    }
                    break;

                case 4:
                    printf("\nEnter new date: ");

                    if (readLine(updated.date,
                                 sizeof(updated.date))) {
                        edited = 1;
                    }
                    else {
                        printf("\nInvalid date...!!!");
                    }
                    break;

                case 5:

                    printf("\nEnter new description: ");

                    if (!readLine(updated.description,
                                  sizeof(updated.description))) {
                        printf("\nInvalid description...!!!");
                        break;
                    }

                    printf("\nEnter new category: ");

                    if (!readLine(updated.category,
                                  sizeof(updated.category))) {
                        printf("\nInvalid category...!!!");
                        break;
                    }

                    printf("\nEnter new amount: ");

                    if (!readAmount(&updated.amount)) {
                        printf("\nInvalid amount...!!!");
                        break;
                    }

                    printf("\nEnter new date: ");

                    if (!readLine(updated.date,
                                  sizeof(updated.date))) {
                        printf("\nInvalid date...!!!");
                        break;
                    }

                    edited = 1;
                    break;

                case 6:
                    printf("\nEditing cancelled...!!!");
                    break;

                default:
                    break;
            }

            if (edited) {
                expense = updated;
            }
        }

        // Write every record, modified or unchanged.

        if (fprintf(temp,
            "Expense ID: %d\n"
            "Description: %s\n"
            "Category: %s\n"
            "Amount: %.2f\n"
            "Date: %s\n"
            "-----------------------------\n",
            expense.ExpID,
            expense.description,
            expense.category,
            expense.amount,
            expense.date) < 0) {

            writeError = 1;
            break;
        }
    }

    if (scanResult != EOF || ferror(fp)) {
        readError = 1;
    }

    fclose(fp);

    if (fclose(temp) != 0) {
        writeError = 1;
    }

    if (readError || writeError) {
        printf("\nFile reading/writing error...!!!");
        remove("expenses.tmp");
        return;
    }

    if (!found) {
        printf("\nExpense with ID %d not found...!!!", target);
        remove("expenses.tmp");
        return;
    }

    if (!edited) {
        remove("expenses.tmp");
        printf("\nNo changes made to the expense.");
        return;
    }

    // Backup original file before replacement.

    remove("expenses.bak");

    if (rename("expenses.txt", "expenses.bak") != 0) {
        printf("\nError backing up original file...!!!");
        remove("expenses.tmp");
        return;
    }

    if (rename("expenses.tmp", "expenses.txt") != 0) {

        printf("\nError replacing original file...!!!");

        // Restore original file.
        if (rename("expenses.bak", "expenses.txt") != 0) {
            printf("\nWARNING: Backup restoration failed!");
            printf("\nYour original data remains in expenses.bak");
        }

        remove("expenses.tmp");
        return;
    }

    remove("expenses.bak");

    printf("\nExpense updated successfully...!!!");
}

int readLine(char str[], int size) {
    if (fgets(str, size, stdin) == NULL)
        return 0;

    char *newline = strchr(str, '\n');

    if (newline != NULL) {
        *newline = '\0';
    }
    else if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    return 1;
}

int readInteger(int *value) {
    char input[50], *endptr;
    long num;

    if (!readLine(input, sizeof(input)))
        return 0;

    errno = 0;
    num = strtol(input, &endptr, 10);

    while (isspace((unsigned char)*endptr))
        endptr++;

    if (endptr == input || *endptr != '\0' ||
        errno == ERANGE || num < 1 || num > 2147483647)
        return 0;

    *value = (int)num;
    return 1;
}

int readAmount(float *amount) {
    char input[50], *endptr;
    float num;

    if (!readLine(input, sizeof(input)))
        return 0;

    errno = 0;
    num = strtof(input, &endptr);

    while (isspace((unsigned char)*endptr))
        endptr++;

    if (endptr == input || *endptr != '\0' ||
        errno == ERANGE || !isfinite(num) || num <= 0)
        return 0;

    *amount = num;
    return 1;
}


void deleteExpense(void) {
    int choice;

    printf("\n======== DELETE EXPENSE ========\n");
    printf("1. Delete a Specific Expense\n");
    printf("2. Delete All Expenses\n");
    printf("Enter your choice: ");

    if (!readInteger(&choice)) {
        printf("\nInvalid choice...!!!");
        return;
    }

    FILE *fp;
    fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nError opening File (or) File doesn't exist...!!!");
        return;
    }

    if (fgetc(fp) == EOF) {
        printf("\nFile is empty...!!!");
        fclose(fp);
        return;
    }

    rewind(fp);

    switch (choice) {

        case 1: {
            int target, found = 0;

            printf("\nEnter ExpID to delete: ");

            if (!readInteger(&target)) {
                printf("\nInvalid Expense ID...!!!");
                fclose(fp);
                return;
            }

            FILE *temp;
            temp = fopen("expenses.tmp", "w");

            if (temp == NULL) {
                printf("\nError creating temporary file...!!!");
                fclose(fp);
                return;
            }

            struct Expense expense;

            while (fscanf(fp,
                "Expense ID: %d\n"
                "Description: %99[^\n]\n"
                "Category: %49[^\n]\n"
                "Amount: %f\n"
                "Date: %10[^\n]\n"
                "-----------------------------\n",
                &expense.ExpID,
                expense.description,
                expense.category,
                &expense.amount,
                expense.date) == 5) {

                if (expense.ExpID == target) {
                    found = 1;
                    continue;
                }

                fprintf(temp,
                    "Expense ID: %d\n"
                    "Description: %s\n"
                    "Category: %s\n"
                    "Amount: %.2f\n"
                    "Date: %s\n"
                    "-----------------------------\n",
                    expense.ExpID,
                    expense.description,
                    expense.category,
                    expense.amount,
                    expense.date);
            }

            fclose(fp);
            fclose(temp);

            if (!found) {
                printf("\nExpense with Expense ID %d not found...!!!", target);
                remove("expenses.tmp");
                return;
            }

            if (rename("expenses.txt", "expenses.bak") != 0) {
                printf("\nError creating backup...!!!");
                remove("expenses.tmp");
                return;
            }

            if (rename("expenses.tmp", "expenses.txt") != 0) {
                printf("\nError replacing expense file...!!!");
                rename("expenses.bak", "expenses.txt");
                return;
            }

            remove("expenses.bak");

            printf("\nExpense deleted successfully...!!!");
            break;
        }

        case 2: {
            int confirm;

            fclose(fp);

            printf("\nAre you sure you want to delete ALL expenses?\n");
            printf("1. Yes\n");
            printf("2. No\n");
            printf("Enter your choice: ");

            if (!readInteger(&confirm)) {
                printf("\nInvalid choice...!!!");
                return;
            }

            if (confirm == 1) {
                fp = fopen("expenses.txt", "w");

                if (fp == NULL) {
                    printf("\nError clearing expense file...!!!");
                    return;
                }

                fclose(fp);
                printf("\nAll expenses deleted successfully...!!!");
            }
            else if (confirm == 2) {
                printf("\nDeletion cancelled...!!!");
            }
            else {
                printf("\nInvalid choice...!!!");
            }

            break;
        }

        default:
            fclose(fp);
            printf("\nInvalid choice...!!!");
            break;
    }
}


void totalExpenses(void) {
    FILE *fp;
    struct Expense expense;
    float total = 0.0f;
    int count = 0;
    int result;

    printf("\n======== TOTAL EXPENSES ========\n");

    fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nError opening File (or) File doesn't exist...!!!");
        return;
    }

    while ((result = fscanf(fp,
        "Expense ID: %d\n"
        "Description: %99[^\n]\n"
        "Category: %49[^\n]\n"
        "Amount: %f\n"
        "Date: %10[^\n]\n"
        "-----------------------------\n",
        &expense.ExpID,
        expense.description,
        expense.category,
        &expense.amount,
        expense.date)) == 5) {

        total += expense.amount;
        count++;
    }

    fclose(fp);

    if (result != EOF) {
        printf("\nError: Invalid expense record found...!!!");
        return;
    }

    if (count == 0) {
        printf("\nNo expenses recorded yet...!!!");
        return;
    }

    printf("\nTotal Number of Expenses: %d", count);
    printf("\nTotal Amount Spent: Rs. %.2f\n", total);
}


void categorySummary(void) {
    FILE *fp;
    struct Expense expense;

    char categories[100][50];
    float totals[100] = {0};
    int counts[100] = {0};

    int categoryCount = 0;
    int found, result;

    printf("\n======== CATEGORY SUMMARY ========\n");

    fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nError opening File (or) File doesn't exist...!!!");
        return;
    }

    while ((result = fscanf(fp,
        "Expense ID: %d\n"
        "Description: %99[^\n]\n"
        "Category: %49[^\n]\n"
        "Amount: %f\n"
        "Date: %10[^\n]\n"
        "-----------------------------\n",
        &expense.ExpID,
        expense.description,
        expense.category,
        &expense.amount,
        expense.date)) == 5) {

        found = 0;

        for (int i = 0; i < categoryCount; i++) {
            if (strcmp(categories[i], expense.category) == 0) {
                totals[i] += expense.amount;
                counts[i]++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (categoryCount >= 100) {
                fclose(fp);
                printf("\nMaximum category limit exceeded...!!!");
                return;
            }

            strcpy(categories[categoryCount], expense.category);
            totals[categoryCount] = expense.amount;
            counts[categoryCount] = 1;
            categoryCount++;
        }
    }

    fclose(fp);

    if (result != EOF) {
        printf("\nError: Invalid expense record found...!!!");
        return;
    }

    if (categoryCount == 0) {
        printf("\nNo expenses recorded yet...!!!");
        return;
    }

    printf("\n%-20s %-15s %-15s\n",
           "Category", "Count", "Total Amount");

    printf("--------------------------------------------------\n");

    for (int i = 0; i < categoryCount; i++) {
        printf("%-20s %-15d Rs. %.2f\n",
               categories[i], counts[i], totals[i]);
    }
}


void monthlySummary(void) {
    FILE *fp;
    struct Expense expense;

    int months[1000];
    int years[1000];
    int counts[1000] = {0};
    float totals[1000] = {0};

    int monthCount = 0;
    int day, month, year;
    int found, result;

    printf("\n======== MONTHLY SUMMARY ========\n");

    fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf("\nError opening File (or) File doesn't exist...!!!");
        return;
    }

    while ((result = fscanf(fp,
        "Expense ID: %d\n"
        "Description: %99[^\n]\n"
        "Category: %49[^\n]\n"
        "Amount: %f\n"
        "Date: %10[^\n]\n"
        "-----------------------------\n",
        &expense.ExpID,
        expense.description,
        expense.category,
        &expense.amount,
        expense.date)) == 5) {

        int validDate = 1;

        if (strlen(expense.date) != 10 ||
            expense.date[2] != '-' ||
            expense.date[5] != '-') {
            validDate = 0;
        }

        if (validDate) {
            for (int i = 0; i < 10; i++) {
                if (i != 2 && i != 5 &&
                    (expense.date[i] < '0' ||
                     expense.date[i] > '9')) {
                    validDate = 0;
                    break;
                }
            }
        }

        if (!validDate ||
            sscanf(expense.date, "%2d-%2d-%4d",
                   &day, &month, &year) != 3 ||
            year < 1 || month < 1 || month > 12 ||
            day < 1 || day > 31) {

            fclose(fp);
            printf("\nInvalid date found: %s", expense.date);
            return;
        }

        found = 0;

        for (int i = 0; i < monthCount; i++) {
            if (months[i] == month && years[i] == year) {
                totals[i] += expense.amount;
                counts[i]++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (monthCount >= 1000) {
                fclose(fp);
                printf("\nMaximum monthly record limit exceeded...!!!");
                return;
            }

            months[monthCount] = month;
            years[monthCount] = year;
            totals[monthCount] = expense.amount;
            counts[monthCount] = 1;
            monthCount++;
        }
    }

    fclose(fp);

    if (result != EOF) {
        printf("\nError: Invalid expense record found...!!!");
        return;
    }

    if (monthCount == 0) {
        printf("\nNo expenses recorded yet...!!!");
        return;
    }

    printf("\n%-15s %-15s %-15s\n",
           "Month-Year", "Count", "Total Amount");

    printf("-----------------------------------------------\n");

    for (int i = 0; i < monthCount; i++) {
        printf("%02d-%04d       %-15d Rs. %.2f\n",
               months[i], years[i], counts[i], totals[i]);
    }
}
