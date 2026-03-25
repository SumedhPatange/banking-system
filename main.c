
/*
 * Project Title: Mini Banking System with Transaction Log
 * DA1 - Question 2
 * Course: C Programming
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ── Struct definitions ─────────────────────────────────────────── */

typedef struct {
    int    accNo;
    char   name[50];
    double balance;
} Account;

typedef struct {
    int  accNo;
    char type[10];   /* "DEPOSIT" or "WITHDRAW" */
    double amount;
    char date[20];
} Transaction;

/* ── File names ─────────────────────────────────────────────────── */
#define ACCOUNTS_FILE    "accounts.dat"
#define TRANSACTIONS_FILE "transactions.dat"

/* ── Helper: get current date-time string ───────────────────────── */
void getCurrentDate(char *buf) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(buf, 20, "%Y-%m-%d %H:%M", tm_info);
}

/* ── Function: Check if AccNo already exists ────────────────────── */
int accountExists(int accNo) {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) return 0;
    Account a;
    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accNo == accNo) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

/* ── Function 1: Create account ─────────────────────────────────── */
void createAccount() {
    Account a;
    printf("\n--- Create New Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    /* Validate: no duplicate AccNo */
    if (accountExists(a.accNo)) {
        printf("Error: Account %d already exists.\n", a.accNo);
        return;
    }
    if (a.accNo <= 0) {
        printf("Error: Account number must be positive.\n");
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Deposit (min 500): ");
    scanf("%lf", &a.balance);
    if (a.balance < 500) {
        printf("Error: Minimum initial deposit is 500.\n");
        return;
    }

    FILE *fp = fopen(ACCOUNTS_FILE, "ab");
    if (!fp) { printf("File error.\n"); return; }
    fwrite(&a, sizeof(Account), 1, fp);
    fclose(fp);

    printf("Account created successfully! AccNo: %d\n", a.accNo);
}

/* ── Function: Log a transaction ─────────────────────────────────── */
void logTransaction(int accNo, const char *type, double amount) {
    Transaction t;
    t.accNo  = accNo;
    t.amount = amount;
    strcpy(t.type, type);
    getCurrentDate(t.date);

    FILE *fp = fopen(TRANSACTIONS_FILE, "ab");
    if (!fp) return;
    fwrite(&t, sizeof(Transaction), 1, fp);
    fclose(fp);
}

/* ── Function 2: Deposit ─────────────────────────────────────────── */
void deposit() {
    int accNo;
    double amount;
    printf("\n--- Deposit ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    if (!accountExists(accNo)) {
        printf("Error: Account not found.\n");
        return;
    }
    printf("Enter deposit amount: ");
    scanf("%lf", &amount);
    if (amount <= 0) {
        printf("Error: Amount must be positive.\n");
        return;
    }

    /* Read all accounts, update matching one, write back */
    FILE *fp = fopen(ACCOUNTS_FILE, "rb+");
    if (!fp) { printf("File error.\n"); return; }
    Account a;
    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accNo == accNo) {
            a.balance += amount;
            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, fp);
            printf("Deposited %.2f. New balance: %.2f\n", amount, a.balance);
            fclose(fp);
            logTransaction(accNo, "DEPOSIT", amount);
            return;
        }
    }
    fclose(fp);
}

/* ── Function 3: Withdraw ────────────────────────────────────────── */
void withdraw() {
    int accNo;
    double amount;
    printf("\n--- Withdraw ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    if (!accountExists(accNo)) {
        printf("Error: Account not found.\n");
        return;
    }
    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);
    if (amount <= 0) {
        printf("Error: Amount must be positive.\n");
        return;
    }

    FILE *fp = fopen(ACCOUNTS_FILE, "rb+");
    if (!fp) { printf("File error.\n"); return; }
    Account a;
    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accNo == accNo) {
            if (a.balance - amount < 0) {
                printf("Error: Insufficient balance. Current balance: %.2f\n", a.balance);
                fclose(fp);
                return;
            }
            a.balance -= amount;
            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, fp);
            printf("Withdrawn %.2f. New balance: %.2f\n", amount, a.balance);
            fclose(fp);
            logTransaction(accNo, "WITHDRAW", amount);
            return;
        }
    }
    fclose(fp);
}

/* ── Function 4: View account summary ───────────────────────────── */
void viewAccount() {
    int accNo;
    printf("\n--- Account Summary ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) { printf("No accounts found.\n"); return; }
    Account a;
    int found = 0;
    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accNo == accNo) {
            printf("============================\n");
            printf("  Account No : %d\n", a.accNo);
            printf("  Name       : %s\n", a.name);
            printf("  Balance    : %.2f\n", a.balance);
            printf("============================\n");
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Account not found.\n");
}

/* ── Function 5: Search account ─────────────────────────────────── */
void searchAccount() {
    int accNo;
    printf("\n--- Search Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) { printf("No accounts found.\n"); return; }
    Account a;
    int found = 0;
    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accNo == accNo) {
            printf("Found: AccNo=%d | Name=%s | Balance=%.2f\n",
                   a.accNo, a.name, a.balance);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("No account found with AccNo %d.\n", accNo);
}

/* ── Function 6: View last 5 transactions ───────────────────────── */
void viewLastTransactions() {
    int accNo;
    printf("\n--- Last 5 Transactions ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");
    if (!fp) { printf("No transactions found.\n"); return; }

    /* Load all matching transactions into a buffer */
    Transaction buf[1000];
    int count = 0;
    Transaction t;
    while (fread(&t, sizeof(Transaction), 1, fp)) {
        if (t.accNo == accNo) buf[count++] = t;
    }
    fclose(fp);

    if (count == 0) {
        printf("No transactions found for account %d.\n", accNo);
        return;
    }

    /* Print last 5 (or fewer if not enough) */
    int start = (count > 5) ? count - 5 : 0;
    printf("%-12s %-10s %-10s %s\n", "AccNo", "Type", "Amount", "Date");
    printf("----------------------------------------------\n");
    for (int i = start; i < count; i++) {
        printf("%-12d %-10s %-10.2f %s\n",
               buf[i].accNo, buf[i].type, buf[i].amount, buf[i].date);
    }
}

/* ── Function 7: Display all accounts ───────────────────────────── */
void displayAllAccounts() {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) { printf("No accounts found.\n"); return; }
    Account a;
    printf("\n%-10s %-20s %-10s\n", "AccNo", "Name", "Balance");
    printf("------------------------------------------\n");
    while (fread(&a, sizeof(Account), 1, fp)) {
        printf("%-10d %-20s %-10.2f\n", a.accNo, a.name, a.balance);
    }
    fclose(fp);
}

/* ── Main menu ──────────────────────────────────────────────────── */
int main() {
    int choice;
    printf("===================================\n");
    printf("   Mini Banking System\n");
    printf("===================================\n");

    do {
        printf("\n1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. View Account Summary\n");
        printf("5. Search Account\n");
        printf("6. View Last 5 Transactions\n");
        printf("7. Display All Accounts\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount();         break;
            case 2: deposit();               break;
            case 3: withdraw();              break;
            case 4: viewAccount();           break;
            case 5: searchAccount();         break;
            case 6: viewLastTransactions();  break;
            case 7: displayAllAccounts();    break;
            case 0: printf("Goodbye!\n");    break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}