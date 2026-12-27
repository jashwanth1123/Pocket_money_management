#include <stdio.h>
#include <string.h>

#define MAX_TX 60
#define REMARK_LEN 45
#define TYPE_LEN 10

char remarks[MAX_TX][REMARK_LEN];
char types[MAX_TX][TYPE_LEN];
float amounts[MAX_TX];
float balancesAfter[MAX_TX];
float currentBalance = 0.0f;
int txCount = 0;

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    } else {
        buffer[0] = '\0';
    }
}

float readNonNegativeAmount(const char *prompt) {
    float value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);
        clearInput();

        if (result == 1 && value >= 0.0f) {
            return value;
        }

        printf("Invalid amount. Enter a number greater than or equal to 0.\n");
    }
}

void recordTransaction(const char *type, float amount, const char *remark) {
    strcpy(types[txCount], type);
    amounts[txCount] = amount;

    strncpy(remarks[txCount], remark, REMARK_LEN - 1);
    remarks[txCount][REMARK_LEN - 1] = '\0';

    if (strcmp(type, "CREDIT") == 0) {
        currentBalance += amount;
    } else {
        currentBalance -= amount;
    }

    balancesAfter[txCount] = currentBalance;
    txCount++;
}

void addCredit(void) {
    float amount;
    char remark[REMARK_LEN];

    if (txCount >= MAX_TX) {
        printf("Transaction limit reached. Cannot add more transactions.\n");
        return;
    }

    amount = readNonNegativeAmount("Enter amount to add: Rs. ");
    while (amount <= 0.0f) {
        printf("Amount must be greater than zero.\n");
        amount = readNonNegativeAmount("Enter amount to add: Rs. ");
    }

    readLine("Enter remarks: ", remark, sizeof(remark));
    if (strlen(remark) == 0) {
        strcpy(remark, "No remarks");
    }

    recordTransaction("CREDIT", amount, remark);
    printf("Credit recorded successfully. Current balance: Rs. %.2f\n",
           currentBalance);
}

void addDebit(void) {
    float amount;
    char remark[REMARK_LEN];

    if (txCount >= MAX_TX) {
        printf("Transaction limit reached. Cannot add more transactions.\n");
        return;
    }

    amount = readNonNegativeAmount("Enter amount to spend: Rs. ");
    while (amount <= 0.0f) {
        printf("Amount must be greater than zero.\n");
        amount = readNonNegativeAmount("Enter amount to spend: Rs. ");
    }

    if (amount > currentBalance) {
        printf("Transaction rejected: insufficient balance.\n");
        printf("Available balance: Rs. %.2f\n", currentBalance);
        return;
    }

    readLine("Enter remarks: ", remark, sizeof(remark));
    if (strlen(remark) == 0) {
        strcpy(remark, "No remarks");
    }

    recordTransaction("DEBIT", amount, remark);
    printf("Debit recorded successfully. Current balance: Rs. %.2f\n",
           currentBalance);
}

void showHistory(void) {
    int i;

    if (txCount == 0) {
        printf("\nNo transactions recorded yet.\n");
        return;
    }

    printf("\n---------------- TRANSACTION HISTORY ----------------\n");
    printf("%-5s %-10s %-12s %-24s %-12s\n",
           "No.", "Type", "Amount", "Remarks", "Balance");
    printf("------------------------------------------------------\n");

    for (i = 0; i < txCount; i++) {
        printf("%-5d %-10s Rs.%-9.2f %-24.24s Rs.%-9.2f\n",
               i + 1, types[i], amounts[i], remarks[i], balancesAfter[i]);
    }

    printf("------------------------------------------------------\n");
    printf("Current balance: Rs. %.2f\n", currentBalance);
}

void showSummary(float openingBalance) {
    int i;
    float totalCredits = 0.0f;
    float totalDebits = 0.0f;

    for (i = 0; i < txCount; i++) {
        if (strcmp(types[i], "CREDIT") == 0) {
            totalCredits += amounts[i];
        } else {
            totalDebits += amounts[i];
        }
    }

    printf("\n--------------- ACCOUNT SUMMARY ----------------\n");
    printf("Opening balance : Rs. %.2f\n", openingBalance);
    printf("Total credits   : Rs. %.2f\n", totalCredits);
    printf("Total debits    : Rs. %.2f\n", totalDebits);
    printf("Current balance : Rs. %.2f\n", currentBalance);
    printf("Transactions    : %d\n", txCount);
    printf("------------------------------------------------\n");
}

int main(void) {
    int choice;
    float openingBalance;

    printf("============================================\n");
    printf("       POCKET MONEY / ALLOWANCE LEDGER\n");
    printf("============================================\n");

    openingBalance = readNonNegativeAmount("Enter opening balance: Rs. ");
    currentBalance = openingBalance;

    do {
        printf("\n--------------- MAIN MENU ----------------\n");
        printf("1. Add money (CREDIT)\n");
        printf("2. Spend money (DEBIT)\n");
        printf("3. View transaction history\n");
        printf("4. View account summary\n");
        printf("5. Exit\n");
        printf("------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid choice. Enter a number from 1 to 5.\n");
            choice = 0;
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addCredit();
                break;
            case 2:
                addDebit();
                break;
            case 3:
                showHistory();
                break;
            case 4:
                showSummary(openingBalance);
                break;
            case 5:
                printf("\nThank you for using Pocket Money Ledger!\n");
                printf("Final balance: Rs. %.2f\n", currentBalance);
                break;
            default:
                printf("Invalid choice. Please select 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
