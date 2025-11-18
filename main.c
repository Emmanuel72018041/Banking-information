#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 5
#define NAME_LEN 30

typedef struct {
    double balance;
    char date[20];
    char type[10];
} Transaction;

typedef struct {
    int accountNumber;
    char name[NAME_LEN];
    double balance;
    Transaction transactions[100];
    int transactionCount;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

void addTransaction(Account *acc, const char *type, double amount) {
    if (acc->transactionCount < 100) {
        Transaction *t = &acc->transactions[acc->transactionCount++];
        t->balance = amount;
        strncpy(t->type, type, sizeof(t->type) - 1);
        time_t now = time(NULL);
        struct tm *timenow = localtime(&now);
        strftime(t->date, sizeof(t->date), "%Y-%m-%d %H:%M:%S", timenow);
    }
}

void openAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Maximum accounts reached.\n");
        return;
    }
    Account *acc = &accounts[accountCount];
    acc->accountNumber = 1000 + accountCount;
    printf("Enter customer name: ");
    getchar();
    fgets(acc->name, NAME_LEN, stdin);
    acc->name[strcspn(acc->name, "\n")] = 0;
    printf("Enter initial deposit amount: ");
    scanf("%lf", &acc->balance);
    acc->transactionCount = 0;
    addTransaction(acc, "deposit", acc->balance);
    printf("Account created successfully! Account Number: %d\n", acc->accountNumber);
    accountCount++;
}

int findAccount(int accNum) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accNum)
            return i;
    }
    return -1;
}

void deposit() {
    int accNum;
    double amount;
    printf("Enter account number: ");
    scanf("%d", &accNum);
    int idx = findAccount(accNum);
    if (idx == -1) {
        printf("Account not found.\n");
        return;
    }
    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);
    accounts[idx].balance += amount;
    addTransaction(&accounts[idx], "deposit", amount);
    printf("Deposit successful! New balance: %.2lf\n", accounts[idx].balance);
}

void withdraw() {
    int accNum;
    double amount;
    printf("Enter account number: ");
    scanf("%d", &accNum);
    int idx = findAccount(accNum);
    if (idx == -1) {
        printf("Account not found.\n");
        return;
    }
    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);
    if (amount > accounts[idx].balance) {
        printf("Insufficient funds.\n");
        return;
    }
    accounts[idx].balance -= amount;
    addTransaction(&accounts[idx], "withdrawal", amount);
    printf("Withdrawal successful! New balance: %.2lf\n", accounts[idx].balance);
}

void showTransactions() {
    int accNum;
    printf("Enter account number: ");
    scanf("%d", &accNum);
    int idx = findAccount(accNum);
    if (idx == -1) {
        printf("Account not found.\n");
        return;
    }
    Account *acc = &accounts[idx];
    printf("Transaction History for %s (Account %d):\n", acc->name, acc->accountNumber);
    for (int i = 0; i < acc->transactionCount; i++) {
        printf("%s - %s: %.2lf\n", acc->transactions[i].date, acc->transactions[i].type, acc->transactions[i].balance);
    }
}

void checkBalance() {
    int accNum;
    printf("Enter account number: ");
    scanf("%d", &accNum);
    int idx = findAccount(accNum);
    if (idx == -1) {
        printf("Account not found.\n");
        return;
    }
    printf("Current balance: %.2lf\n", accounts[idx].balance);
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Banking System Menu ---\n");
        printf("1. Open Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check Balance\n");
        printf("5. Show Transactions\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: openAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5: showTransactions(); break;
            case 6: return 0;
            default: printf("Invalid choice.\n");
        }
    }
}
