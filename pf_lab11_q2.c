#include <stdio.h>
#include <string.h>

//pf lab 11 question 2
struct Transaction {
    char type[20];       // Deposit or Withdrawal
    double amount;
    char date[20];       // Manual date input
};

struct Account {
    int accNumber;
    char name[100];
    int type;            // Saving, Current, Fixed Deposit
    double balance;
    double minBalance;
    double interestRate;
    char creationDate[20];
    char lastTransactionDate[20];
    struct Transaction transactions[100]; // up to 100 transactions
    int transactionCount;
};

// Function to create a new account
void createAccount(struct Account *acc, int accNumber) {
    int typeChoice;
    acc->accNumber = accNumber;

    printf("Enter account holder name: ");
    scanf(" %[^\n]s", acc->name);

    printf("Enter account creation date (DD-MM-YYYY): ");
    scanf(" %s", acc->creationDate);
    strcpy(acc->lastTransactionDate, acc->creationDate);

    printf("Select account type:\n1. Savings\n2. Current\n3. Fixed Deposit\nChoice: ");
    scanf("%d", &typeChoice);

    acc->type = typeChoice;

    if(typeChoice == 1) { acc->minBalance = 1000; acc->interestRate = 4; }
    else if(typeChoice == 2) { acc->minBalance = 5000; acc->interestRate = 0; }
    else if(typeChoice == 3) { acc->minBalance = 10000; acc->interestRate = 7; }
    else { printf("Invalid type, defaulting to Savings.\n"); acc->type = 1; acc->minBalance = 1000; acc->interestRate = 4; }

    acc->balance = 0;
    acc->transactionCount = 0;

    printf("Account created successfully on %s\n", acc->creationDate);
}

// Deposit money
void deposit(struct Account *acc) {
    double amount;
    char date[20];

    printf("Enter deposit amount: $");
    scanf("%lf", &amount);
    printf("Enter transaction date (DD-MM-YYYY): ");
    scanf(" %s", date);

    acc->balance += amount;
    strcpy(acc->lastTransactionDate, date);

    strcpy(acc->transactions[acc->transactionCount].type, "Deposit");
    acc->transactions[acc->transactionCount].amount = amount;
    strcpy(acc->transactions[acc->transactionCount].date, date);
    acc->transactionCount++;

    printf("Deposited $%.2lf successfully. Current balance: $%.2lf\n", amount, acc->balance);
}

// Withdraw money
void withdraw(struct Account *acc) {
    double amount;
    char date[20];

    printf("Enter withdrawal amount: $");
    scanf("%lf", &amount);
    if(acc->balance - amount < acc->minBalance) {
        printf("Cannot withdraw. Minimum balance of $%.2lf must be maintained.\n", acc->minBalance);
        return;
    }

    printf("Enter transaction date (DD-MM-YYYY): ");
    scanf(" %s", date);

    acc->balance -= amount;
    strcpy(acc->lastTransactionDate, date);

    strcpy(acc->transactions[acc->transactionCount].type, "Withdrawal");
    acc->transactions[acc->transactionCount].amount = amount;
    strcpy(acc->transactions[acc->transactionCount].date, date);
    acc->transactionCount++;

    printf("Withdrew $%.2lf successfully. Current balance: $%.2lf\n", amount, acc->balance);
}

// Display account info
void displayAccount(struct Account acc) {
    printf("\nAccount Number: %d\n", acc.accNumber);
    printf("Name: %s\n", acc.name);
    printf("Account Type: %s\n", acc.type==1?"Savings":acc.type==2?"Current":"Fixed Deposit");
    printf("Balance: $%.2lf\n", acc.balance);
    printf("Minimum Balance: $%.2lf\n", acc.minBalance);
    printf("Interest Rate: %.2lf%%\n", acc.interestRate);
    printf("Account Creation Date: %s\n", acc.creationDate);
    printf("Last Transaction Date: %s\n", acc.lastTransactionDate);
}

// Display transaction history
void showTransactions(struct Account acc) {
    int i;
    if(acc.transactionCount == 0) {
        printf("No transactions yet.\n");
        return;
    }
    printf("\nTransaction History:\n");
    for(i=0; i<acc.transactionCount; i++) {
        printf("%d. %s of $%.2lf on %s\n", i+1, acc.transactions[i].type, acc.transactions[i].amount, acc.transactions[i].date);
    }
}

int main() {
    struct Account accounts[50]; // max 50 accounts
    int accountCount = 0;
    int choice, accNumber;

    do {
        printf("\n--- Bank Account Management System ---\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Display Account Info\n");
        printf("5. Show Transaction History\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                accountCount++;
                createAccount(&accounts[accountCount-1], accountCount);
                break;
            case 2:
                printf("Enter account number: ");
                scanf("%d", &accNumber);
                if(accNumber <=0 || accNumber > accountCount) { printf("Invalid account number!\n"); break; }
                deposit(&accounts[accNumber-1]);
                break;
            case 3:
                printf("Enter account number: ");
                scanf("%d", &accNumber);
                if(accNumber <=0 || accNumber > accountCount) { printf("Invalid account number!\n"); break; }
                withdraw(&accounts[accNumber-1]);
                break;
            case 4:
                printf("Enter account number: ");
                scanf("%d", &accNumber);
                if(accNumber <=0 || accNumber > accountCount) { printf("Invalid account number!\n"); break; }
                displayAccount(accounts[accNumber-1]);
                break;
            case 5:
                printf("Enter account number: ");
                scanf("%d", &accNumber);
                if(accNumber <=0 || accNumber > accountCount) { printf("Invalid account number!\n"); break; }
                showTransactions(accounts[accNumber-1]);
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 0);

    return 0;
}

