#include <stdio.h>

struct BankAccount
{
    int accountNumber;
    char accountHolderName[50];
    float balance;
};

void createAccount(struct BankAccount *account, int *count)
{
    printf("Enter account number: ");
    scanf("%d", &account->accountNumber);

    printf("Enter account holder name: ");
    scanf("%49s", account->accountHolderName);

    printf("Enter initial balance: ");
    scanf("%f", &account->balance);

    if (account->balance < 0) {
        printf("Invalid initial balance. Account not created.\n");
        return;
    }

    (*count)++;
    printf("Account created successfully!\n");
}

void displayAccount(struct BankAccount account)
{
    printf("Account Number: %d\n", account.accountNumber);
    printf("Account Holder Name: %s\n", account.accountHolderName);
    printf("Balance: %.2f\n", account.balance);
}

void deposit(struct BankAccount accounts[], int count)
{
    int key;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &key);
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == key) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            if (amount <= 0) {
                printf("Invalid amount. Deposit failed.\n");
            } else {
                accounts[i].balance += amount;
                printf("Amount deposited successfully!\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(struct BankAccount accounts[], int count)
{
    int key;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &key);
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == key) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);
            if (amount <= 0) {
                printf("Invalid amount. Withdrawal failed.\n");
            } else if (amount > accounts[i].balance) {
                printf("Insufficient balance. Withdrawal failed.\n");
            } else {
                accounts[i].balance -= amount;
                printf("Amount withdrawn successfully!\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

int main(void)
{
    struct BankAccount accounts[100];
    int count = 0;
    int choice;

    do {
        printf("\n==========Mini Banking System=======\n");
        printf("\n1. Create Account\n");
        printf("\n2. Display Account\n");
        printf("\n3. Deposit\n");
        printf("\n4. Withdraw\n");
        printf("\n5. Exit\n");
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                if (count >= 100) {
                    printf("Account limit reached.\n");
                } else {
                    createAccount(&accounts[count], &count);
                }
                break;
            case 2:
                if (count == 0) {
                    printf("No accounts found.\n");
                } else {
                    int key;
                    int found = 0;
                    printf("Enter account number: ");
                    scanf("%d", &key);
                    for (int i = 0; i < count; i++) {
                        if (accounts[i].accountNumber == key) {
                            displayAccount(accounts[i]);
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        printf("Account not found.\n");
                    }
                }
                break;
            case 3:
                deposit(accounts, count);
                break;
            case 4:
                withdraw(accounts, count);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
    return 0;
}
