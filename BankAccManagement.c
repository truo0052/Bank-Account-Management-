#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef unsigned short int fourDigit;
typedef double balance;

void displayMenu(void) {
    printf("\nBank Account System Menu:\n");
    printf("1. Create Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Display Account Details\n");
    printf("5. Exit\n");
    printf("Enter your Choice: ");
}

void displayAccountType(void) {
    printf("Select account type:\n");
    printf("1. Chequing\n");
    printf("2. Savings\n");
    printf("3. Readiline\n");
    printf("Enter your choice: ");
}

typedef enum {
    CHEQUING = 1,
    SAVINGS = 2,
    READILINE = 3
} AccountType;

typedef struct {
    char accountHName[50];
    fourDigit accountID;
    balance accountBalance;
    AccountType accType;
} BankAccount;

const char* getAccountTypeName(AccountType type) {
    switch (type) {
        case 1 : return "Chequing";
            case 2 : return "Savings";
            case 3 : return "Readiline";
            default: return "Chequing";

    }
}

int main(void) {
    int choice;
    BankAccount *accounts = NULL;  // Pointer to dynamic array of accounts
    int numAccounts = 0;           // Current number of accounts
    int capacity = 0;

    do {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {  // Create Account
                if (numAccounts == 0) {
                    // First account - use malloc
                    accounts = (BankAccount *)malloc(sizeof(BankAccount));
                    if (accounts == NULL) {
                        printf("Memory allocation failed!\n");
                        exit(1);
                    }
                    capacity = 1;
                } else {
                    capacity++;
                    BankAccount *temp = (BankAccount *)realloc(accounts, capacity * sizeof(BankAccount));
                    if (temp == NULL) {
                        printf("Memory reallocation failed!\n");
                        free(accounts);
                        exit(1);
                    }
                    accounts = temp;
                }

                printf("Enter account holder's name: ");
                while (getchar() != '\n') {}
                int validName = 0;
                while (!validName) {
                    fgets(accounts[numAccounts].accountHName, 50, stdin);
                    accounts[numAccounts].accountHName[strcspn(accounts[numAccounts].accountHName, "\n")] = '\0';
                    
                    validName = 1;
                    for (int i = 0; accounts[numAccounts].accountHName[i] != '\0'; i++) {
                        if (!isalpha(accounts[numAccounts].accountHName[i]) && accounts[numAccounts].accountHName[i] != ' ') {
                            validName = 0;
                            printf("Error: Name must contain only letters and spaces. \nTry again: ");
                            break;
                        }
                    }
                    if (strlen(accounts[numAccounts].accountHName) == 0) {
                        validName = 0;
                        printf("Error: Name cannot be empty. \nTry again: ");
                    }
                }

                // Display and get account type
                displayAccountType();
                int typeChoice;
                if (scanf("%d", &typeChoice) != 1) {
                    printf("Invalid input. Defaulting to Chequing.\n");
                    accounts[numAccounts].accType = CHEQUING;
                    while (getchar() != '\n');
                } else if (typeChoice >= 1 && typeChoice <= 3) {
                    accounts[numAccounts].accType = (AccountType)typeChoice;
                } else {
                    printf("Invalid account type. Defaulting to Chequing.\n");
                    accounts[numAccounts].accType = CHEQUING;
                }

                // Get initial deposit
                printf("Enter initial deposit amount: $");
                if (scanf("%lf", &accounts[numAccounts].accountBalance) != 1) {
                    printf("Error: Invalid deposit amount.\n");
                    while (getchar() != '\n');
                    capacity--;  // Rollback
                    continue;
                }

                if (accounts[numAccounts].accountBalance <= 0.00) {
                    printf("Error: Deposit amount must be positive.\n");
                    capacity--;  // Rollback
                    continue;
                }

                // Assign account ID
                int accountPinID = 0;
                int validPin = 0;
                while (!validPin) {
                    printf("Enter account pinID (0-9999): ");
                    if (scanf("%d", &accountPinID) != 1) {
                        printf("Error: PIN must be an integer only.\n");
                        while (getchar() != '\n');
                        continue;
                    }
                    if (accountPinID < 0 || accountPinID > 9999) {
                        printf("Error: PIN must be between 0 and 9999.\n");
                        continue;
                    }
                    validPin = 1;
                }
                accounts[numAccounts].accountID = accountPinID;

                printf("Account created successfully for %s with an initial balance of $%.2lf\nAccount ID:%d\nAccount Type:%s\n", accounts[numAccounts].accountHName,accounts[numAccounts].accountBalance, accountPinID,getAccountTypeName(accounts[numAccounts].accType));

                numAccounts++;
                break;
            }

            case 2: {  // Deposit Money
                // Note to self, create a switch case for the available account because if statement wont work
                if (numAccounts == 0) {
                    printf("No accounts exist. Please create an account first.\n");
                    break;
                }

                printf("Available accounts are: ");
                for (int i = 0; i < numAccounts; i++) {

                    printf("%d)%s %s", i + 1,accounts[i].accountHName , getAccountTypeName(accounts[i].accType));
                    if (i < numAccounts - 1) printf(", ");
                }
                printf("\n");

                int accID;
                printf("Enter your account choice: ");
                if (scanf("%d", &accID) != 1) {
                    printf("Invalid input!\n");
                    while (getchar() != '\n');
                    break;
                }

                if (accID < 1 || accID > numAccounts) {
                    printf("Invalid account ID!\n");
                    break;
                }
                double depositAmount;
                printf("Enter deposit amount: $");
                if (scanf("%lf", &depositAmount) != 1) {
                    printf("Error: Invalid amount.\n");
                    while (getchar() != '\n');
                    break;
                }

                if (depositAmount <= 0) {
                    printf("Error: Deposit amount must be positive.\n");
                } else {
                    accounts[accID - 1].accountBalance += depositAmount;
                    printf("Deposited $%.2f to account ID %d. New Balance: $%.2f", depositAmount, accounts[numAccounts-1].accountID,
                           accounts[accID - 1].accountBalance);
                }
                break;
            }

            case 3: {  // Withdraw Money
                if (numAccounts == 0) {
                    printf("No accounts exist. Please create an account first.\n");
                    break;
                }

                printf("Available accounts are: ");
                for (int i = 0; i < numAccounts; i++) {

                    printf("%d)%s %s", i + 1,accounts[i].accountHName , getAccountTypeName(accounts[i].accType));
                    if (i < numAccounts - 1) printf(", ");
                }
                printf("\n");

                int accID;
                printf("Enter account ID: ");
                if (scanf("%d", &accID) != 1) {
                    printf("Invalid input!\n");
                    while (getchar() != '\n');
                    break;
                }

                if (accID < 1 || accID > numAccounts) {
                    printf("Invalid account ID!\n");
                    break;
                }

                double withdrawAmount;
                printf("Enter withdrawal amount: $");
                if (scanf("%lf", &withdrawAmount) != 1) {
                    printf("Error: Invalid amount.\n");
                    while (getchar() != '\n');
                    break;
                }

                if (withdrawAmount <= 0) {
                    printf("Error: Withdrawal amount must be positive.\n");
                } else if (accounts[accID - 1].accountBalance < withdrawAmount) {
                    printf("Error: Insufficient funds!\n");
                } else {
                    accounts[accID - 1].accountBalance -= withdrawAmount;
                    printf("Withdrawal successful! New balance: $%.2f\n",
                           accounts[accID - 1].accountBalance);
                }
                break;
            }

            case 4: {  // Display every account details
                if (numAccounts == 0) { // if the user didn't make an account. show this
                    printf("No accounts exist.\n");
                    break;
                }

                printf("\n===== All Accounts =====\n");
                for (int i = 0; i < numAccounts; i++) {
                    printf("\nAccount ID: %d\n", accounts[i].accountID);
                    printf("Account Holder: %s\n", accounts[i].accountHName);
                    printf("Account Type: ");
                    switch(accounts[i].accType) {
                        case CHEQUING: printf("Chequing\n"); break;
                        case SAVINGS: printf("Savings\n"); break;
                        case READILINE: printf("Readiline\n"); break;
                    }
                    printf("Balance: $%.2f\n", accounts[i].accountBalance);
                    printf("------------------------\n");
                }
                break;
            }

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice. Please try again.\n");
                break;
        }
    } while (choice != 5);

    if (accounts != NULL) {
        free(accounts);
        accounts = NULL;
    }

    return 0;
}