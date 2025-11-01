#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define NAME_LENGTH 50

// Structure to represent a bank account
typedef struct {
    char account_number[20];
    char account_holder[NAME_LENGTH];
    double balance;
} BankAccount;

// Array to store bank accounts
BankAccount accounts[MAX_ACCOUNTS];
int account_count = 0;

// Function to create an account
void create_account() {
    if (account_count >= MAX_ACCOUNTS) {
        printf("Account limit reached. Cannot create more accounts.\n");
        return;
    }

    BankAccount new_account;
    printf("Enter account number: ");
    scanf("%s", new_account.account_number);
    printf("Enter account holder's name: ");
    scanf(" %[^\n]", new_account.account_holder); // Read string with spaces
    new_account.balance = 0.0;

    accounts[account_count++] = new_account;
    printf("Account created for %s with account number %s.\n", new_account.account_holder, new_account.account_number);
}

// Function to check balance
void check_balance() {
    char account_number[20];
    printf("Enter account number to check balance: ");
    scanf("%s", account_number);

    for (int i = 0; i < account_count; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            printf("Balance for account %s: $%.2f\n", account_number, accounts[i].balance);
            return;
        }
    }
    printf("Account not found.\n");
}

// Function for transactions (deposit/withdraw)
void make_transaction() {
    char account_number[20];
    printf("Enter account number for transaction: ");
    scanf("%s", account_number);

    for (int i = 0; i < account_count; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            char transaction_type[10];
            double amount;
            printf("Enter transaction type (deposit/withdraw): ");
            scanf("%s", transaction_type);
            printf("Enter amount: ");
            scanf("%lf", &amount);

            if (strcmp(transaction_type, "deposit") == 0) {
                accounts[i].balance += amount;
                printf("Deposited $%.2f. New balance: $%.2f\n", amount, accounts[i].balance);
            } else if (strcmp(transaction_type, "withdraw") == 0) {
                if (amount > accounts[i].balance) {
                    printf("Insufficient funds.\n");
                } else {
                    accounts[i].balance -= amount;
                    printf("Withdrew $%.2f. New balance: $%.2f\n", amount, accounts[i].balance);
                }
            } else {
                printf("Invalid transaction type.\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

// Main function to run the banking system
int main() {
    int choice;

    while (1) {
        printf("\nSimple Banking System\n");
        printf("1. Create Account\n");
        printf("2. Check Balance\n");
        printf("3. Make Transaction\n");
        printf("4. Exit\n");
        printf("Choose an operation: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_account();
                break;
            case 2:
                check_balance();
                break;
            case 3:
                make_transaction();
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}