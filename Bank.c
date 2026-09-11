#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <time.h>
#include <stdlib.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_BOLD    "\033[1m"

#define FILE_NAME "accounts.dat"
#define MIN_BALANCE 500

typedef struct {
    char acc_Name[100];
    int acc_ID;
    int acc_Balance;
    char Phone_Number[100];
    char acc_Type[20];
    int acc_Pin;
} Account;

// ==================== FUNCTION PROTOTYPES ====================
void clearScreen();
void slowPrint(int time_ms, const char characters[]);
void printLogo();
void OptionPrint();
int ifAccountExists(int acc_No);

void createAccount();      // Option 1
void depositMoney();       // Option 2
void withdrawMoney();      // Option 3
void transferMoney();      // Option 4
void checkBalance();       // Option 5
void displayAllAccounts(); // Option 6
void deleteAccount();      // Option 7

// ==============================================================

int main() {
    int choice;
    while (1) {
        clearScreen();
        printLogo();
        OptionPrint();
        printf(COLOR_YELLOW "\t\t\t>> Enter Your Choice (1-8): " COLOR_RESET);
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf(COLOR_RED "\n\t\t\t[!] Invalid input! Please enter a number.\n" COLOR_RESET);
            system("pause");
            continue;
        }
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositMoney();
                break;
            case 3:
                withdrawMoney();
                break;
            case 4:
                transferMoney();
                break;
            case 5:
                checkBalance();
                break;
            case 6:
                displayAllAccounts();
                break;
            case 7:
                deleteAccount();
                break;
            case 8:
                printf(COLOR_RED "\n\t\t\tThank you for using Goriber Bank System!\n" COLOR_RESET);
                exit(0);
            default:
                printf(COLOR_RED "\n\t\t\t[!] Invalid choice! Select between 1 and 8.\n" COLOR_RESET);
                system("pause");
        }
    }
    return 0;
}

void slowPrint(int time_ms, const char characters[]) {
    if (time_ms <= 0) {
        printf("%s", characters);
        fflush(stdout);
        return;
    }
    int i = 0;
    while (characters[i] != '\0') {
        printf("%c", characters[i]);
        fflush(stdout);
        Sleep(time_ms);
        i++;
    }
}

void clearScreen() {
    system("cls");
}

void printLogo() {
    int tim = 0;
    time_t now = time(NULL);
    char timeStr[100];
    struct tm *t = localtime(&now);
    strftime(timeStr, sizeof(timeStr), "%d-%b-%Y %I:%M %p", t);

    slowPrint(tim, COLOR_RED "\t\t\t=========================================================\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW "  _______ .______        ___      .__   __.  __  ___   " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW " /  _____||   _  \\      /   \\     |  \\ |  | |  |/  /   " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW "|  |  __  |  |_)  |    /  ^  \\    |   \\|  | |  '  /    " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW "|  | |_ | |   _  <    /  /_\\  \\   |  . `  | |    <     " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW "|  |__| | |  |_)  |  /  _____  \\  |  |\\   | |  .  \\    " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|" COLOR_YELLOW " \\______| |______/  /__/     \\__\\ |__| \\__| |__|\\__\\   " COLOR_RED "|\n" COLOR_RESET);
    slowPrint(tim, COLOR_RED "\t\t\t|-------------------------------------------------------|\n" COLOR_RESET);

    char welcomeMsg[250];
    snprintf(welcomeMsg, sizeof(welcomeMsg),
             COLOR_RED "\t\t\t|" COLOR_CYAN "  Welcome to Goriber Bank " COLOR_RESET "| " COLOR_YELLOW "%s " COLOR_RED "      |\n" COLOR_RESET, timeStr);
    slowPrint(tim, welcomeMsg);

    slowPrint(tim, COLOR_RED "\t\t\t=========================================================\n" COLOR_RESET);
}

void OptionPrint() {
    int tim = 5; // Typewriter menu options
    slowPrint(tim, COLOR_BLUE "\t\t\t=================== MAIN MENU OPTIONS ===================\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [1] " COLOR_GREEN "Create New Account\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [2] " COLOR_GREEN "Deposit Money\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [3] " COLOR_GREEN "Withdraw Money\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [4] " COLOR_GREEN "Transfer Funds\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [5] " COLOR_GREEN "Check Balance & Account Details\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [6] " COLOR_GREEN "View All Accounts (Admin View)\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [7] " COLOR_GREEN "Delete / Close Account\n" COLOR_RESET);
    slowPrint(tim, COLOR_CYAN "\t\t\t   [8] " COLOR_RED   "Exit Program\n" COLOR_RESET);
    slowPrint(tim, COLOR_BLUE "\t\t\t=========================================================\n" COLOR_RESET);
}

int ifAccountExists(int acc_No) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        return 0;
    }
    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.acc_ID == acc_No) {
            fclose(fp);
            return 1; // Account Found
        }
    }
    fclose(fp);
    return 0;
}

void createAccount() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== CREATE NEW ACCOUNT ===================\n\n" COLOR_RESET);
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        slowPrint(5, COLOR_RED "\t\t\t[!] Error opening database file!\n" COLOR_RESET);
        system("pause");
        return;
    }
    Account newAcc;
    printf(COLOR_YELLOW "\t\t\tEnter Account ID (e.g. 1001): " COLOR_RESET);
    scanf("%d", &newAcc.acc_ID);
    if (newAcc.acc_ID <= 0) {
        printf(COLOR_RED "\n\t\t\t[!] Invalid Account ID!\n" COLOR_RESET);
        fclose(fp);
        system("pause");
        return;
    }
    if (ifAccountExists(newAcc.acc_ID)) {
        printf(COLOR_RED "\n\t\t\t[!] Error: Account ID %d already exists!\n" COLOR_RESET, newAcc.acc_ID);
        fclose(fp);
        system("pause");
        return;
    }
    printf(COLOR_YELLOW "\t\t\tEnter Account Holder Name: " COLOR_RESET);
    getchar(); // Clear input buffer
    fgets(newAcc.acc_Name, sizeof(newAcc.acc_Name), stdin);
    newAcc.acc_Name[strcspn(newAcc.acc_Name, "\n")] = '\0';

    printf(COLOR_YELLOW "\t\t\tSelect Account Type [1. Savings / 2. Current]: " COLOR_RESET);
    int typeChoice;
    scanf("%d", &typeChoice);
    if (typeChoice == 2) {
        strcpy(newAcc.acc_Type, "Current");
    } else {
        strcpy(newAcc.acc_Type, "Savings");
    }
    printf(COLOR_YELLOW "\t\t\tEnter Phone Number: " COLOR_RESET);
    scanf("%s", newAcc.Phone_Number);

    printf(COLOR_YELLOW "\t\t\tSet 4-Digit Security PIN (Number): " COLOR_RESET);
    scanf("%d", &newAcc.acc_Pin);

    printf(COLOR_YELLOW "\t\t\tEnter Initial Deposit (Min BDT %d): BDT " COLOR_RESET, MIN_BALANCE);
    scanf("%d", &newAcc.acc_Balance);
    if (newAcc.acc_Balance < MIN_BALANCE) {
        printf(COLOR_RED "\n\t\t\t[!] Error: Initial deposit must be at least BDT %d\n" COLOR_RESET, MIN_BALANCE);
        fclose(fp);
        system("pause");
        return;
    }
    fwrite(&newAcc, sizeof(Account), 1, fp);
    fclose(fp);
    printf(COLOR_GREEN "\n\t\t\t[+] Account Created Successfully!\n" COLOR_RESET);
    printf(COLOR_CYAN "\t\t\tID: %d | Holder: %s | Balance: %d BDT\n\n" COLOR_RESET,
           newAcc.acc_ID, newAcc.acc_Name, newAcc.acc_Balance);

    system("pause");
}

void depositMoney() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== DEPOSIT MONEY ===================\n\n" COLOR_RESET);
    int targetID, found = 0, amount;
    printf(COLOR_YELLOW "\t\t\tEnter Account ID: " COLOR_RESET);
    scanf("%d", &targetID);

    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Database file not found.\n" COLOR_RESET);
        system("pause");
        return;
    }
    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.acc_ID == targetID) {
            found = 1;
            printf(COLOR_CYAN "\n\t\t\tAccount Found: %s (%s Account)\n" COLOR_RESET, acc.acc_Name, acc.acc_Type);
            printf(COLOR_GREEN "\t\t\tCurrent Balance: %d BDT\n" COLOR_RESET, acc.acc_Balance);

            printf(COLOR_YELLOW "\n\t\t\tEnter Deposit Amount: BDT " COLOR_RESET);
            scanf("%d", &amount);

            if (amount <= 0) {
                printf(COLOR_RED "\n\t\t\t[!] Invalid deposit amount!\n" COLOR_RESET);
                fclose(fp);
                system("pause");
                return;
            }
            acc.acc_Balance += amount;
            fseek(fp, -((long)sizeof(Account)), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);
            printf(COLOR_GREEN "\n\t\t\t[+] Deposit Successful!\n" COLOR_RESET);
            printf(COLOR_GREEN "\t\t\tNew Balance: %d BDT\n\n" COLOR_RESET, acc.acc_Balance);
            break;
        }
    }
    fclose(fp);
    if (!found) {
        printf(COLOR_RED "\n\t\t\t[!] Account ID %d not found!\n" COLOR_RESET, targetID);
    }

    system("pause");
}

void withdrawMoney() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== WITHDRAW MONEY ===================\n\n" COLOR_RESET);

    int targetID, inputPin, amount, found = 0;
    printf(COLOR_YELLOW "\t\t\tEnter Account ID: " COLOR_RESET);
    scanf("%d", &targetID);
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Database file not found.\n" COLOR_RESET);
        system("pause");
        return;
    }
    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.acc_ID == targetID) {
            found = 1;
            printf(COLOR_YELLOW "\t\t\tEnter Security PIN: " COLOR_RESET);
            scanf("%d", &inputPin);

            if (acc.acc_Pin != inputPin) {
                printf(COLOR_RED "\n\t\t\t[!] Incorrect PIN! Access Denied.\n" COLOR_RESET);
                fclose(fp);
                system("pause");
                return;
            }

            printf(COLOR_CYAN "\n\t\t\tAccount Holder: %s\n" COLOR_RESET, acc.acc_Name);
            printf(COLOR_GREEN "\t\t\tCurrent Balance: %d BDT\n" COLOR_RESET, acc.acc_Balance);

            printf(COLOR_YELLOW "\n\t\t\tEnter Withdrawal Amount: BDT " COLOR_RESET);
            scanf("%d", &amount);

            if (amount <= 0) {
                printf(COLOR_RED "\n\t\t\t[!] Invalid withdrawal amount!\n" COLOR_RESET);
            } else if (acc.acc_Balance - amount < MIN_BALANCE) {
                printf(COLOR_RED "\n\t\t\t[!] Insufficient Balance! Must retain minimum BDT %d\n" COLOR_RESET, MIN_BALANCE);
            } else {
                acc.acc_Balance -= amount;

                fseek(fp, -((long)sizeof(Account)), SEEK_CUR);
                fwrite(&acc, sizeof(Account), 1, fp);

                printf(COLOR_GREEN "\n\t\t\t[+] Withdrawal Successful!\n" COLOR_RESET);
                printf(COLOR_GREEN "\t\t\tRemaining Balance: %d BDT\n\n" COLOR_RESET, acc.acc_Balance);
            }
            break;
        }
    }
    fclose(fp);
    if (!found) {
        printf(COLOR_RED "\n\t\t\t[!] Account ID %d not found!\n" COLOR_RESET, targetID);
    }

    system("pause");
}

void transferMoney() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== TRANSFER FUNDS ===================\n\n" COLOR_RESET);
    int senderID, receiverID, inputPin, amount;
    printf(COLOR_YELLOW "\t\t\tEnter Sender Account ID: " COLOR_RESET);
    scanf("%d", &senderID);
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Database file not found.\n" COLOR_RESET);
        system("pause");
        return;
    }
    Account sender, receiver, temp;
    long senderPos = -1, receiverPos = -1;
    while (fread(&temp, sizeof(Account), 1, fp) == 1) {
        if (temp.acc_ID == senderID) {
            sender = temp;
            senderPos = ftell(fp) - sizeof(Account);
        }
    }
    if (senderPos == -1) {
        printf(COLOR_RED "\n\t\t\t[!] Sender Account %d not found!\n" COLOR_RESET, senderID);
        fclose(fp);
        system("pause");
        return;
    }
    printf(COLOR_YELLOW "\t\t\tEnter Sender Security PIN: " COLOR_RESET);
    scanf("%d", &inputPin);
    if (sender.acc_Pin != inputPin) {
        printf(COLOR_RED "\n\t\t\t[!] Incorrect PIN! Access Denied.\n" COLOR_RESET);
        fclose(fp);
        system("pause");
        return;
    }
    printf(COLOR_YELLOW "\t\t\tEnter Receiver Account ID: " COLOR_RESET);
    scanf("%d", &receiverID);
    if (senderID == receiverID) {
        printf(COLOR_RED "\n\t\t\t[!] Cannot transfer money to the same account!\n" COLOR_RESET);
        fclose(fp);
        system("pause");
        return;
    }
    rewind(fp);
    while (fread(&temp, sizeof(Account), 1, fp) == 1) {
        if (temp.acc_ID == receiverID) {
            receiver = temp;
            receiverPos = ftell(fp) - sizeof(Account);
        }
    }
    if (receiverPos == -1) {
        printf(COLOR_RED "\n\t\t\t[!] Receiver Account %d not found!\n" COLOR_RESET, receiverID);
        fclose(fp);
        system("pause");
        return;
    }
    printf(COLOR_CYAN "\n\t\t\tTransfer From: %s -> To: %s\n" COLOR_RESET, sender.acc_Name, receiver.acc_Name);
    printf(COLOR_GREEN "\t\t\tAvailable Balance: %d BDT\n" COLOR_RESET, sender.acc_Balance);
    printf(COLOR_YELLOW "\n\t\t\tEnter Transfer Amount: BDT " COLOR_RESET);
    scanf("%d", &amount);
    if (amount <= 0) {
        printf(COLOR_RED "\n\t\t\t[!] Invalid transfer amount!\n" COLOR_RESET);
    } else if (sender.acc_Balance - amount < MIN_BALANCE) {
        printf(COLOR_RED "\n\t\t\t[!] Sender must retain minimum BDT %d\n" COLOR_RESET, MIN_BALANCE);
    } else {
        sender.acc_Balance -= amount;
        receiver.acc_Balance += amount;
        fseek(fp, senderPos, SEEK_SET);
        fwrite(&sender, sizeof(Account), 1, fp);

        // Update Receiver
        fseek(fp, receiverPos, SEEK_SET);
        fwrite(&receiver, sizeof(Account), 1, fp);
        printf(COLOR_GREEN "\n\t\t\t[+] Fund Transfer Successful!\n" COLOR_RESET);
        printf(COLOR_GREEN "\t\t\t%d BDT transferred to %s (ID: %d)\n" COLOR_RESET, amount, receiver.acc_Name, receiver.acc_ID);
        printf(COLOR_CYAN "\t\t\tSender New Balance: %d BDT\n\n" COLOR_RESET, sender.acc_Balance);
    }

    fclose(fp);
    system("pause");
}

void checkBalance() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== CHECK BALANCE ===================\n\n" COLOR_RESET);

    int targetID, inputPin, found = 0;

    printf(COLOR_YELLOW "\t\t\tEnter Account ID: " COLOR_RESET);
    scanf("%d", &targetID);

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Database file is empty!\n" COLOR_RESET);
        system("pause");
        return;
    }

    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.acc_ID == targetID) {
            found = 1;
            printf(COLOR_YELLOW "\t\t\tEnter Security PIN: " COLOR_RESET);
            scanf("%d", &inputPin);

            if (acc.acc_Pin != inputPin) {
                printf(COLOR_RED "\n\t\t\t[!] Incorrect PIN! Access Denied.\n" COLOR_RESET);
                fclose(fp);
                system("pause");
                return;
            }

            printf(COLOR_BLUE "\n\t\t\t---------------------------------------------------\n" COLOR_RESET);
            printf(COLOR_CYAN "\t\t\t Account ID      : %d\n" COLOR_RESET, acc.acc_ID);
            printf(COLOR_CYAN "\t\t\t Holder Name     : %s\n" COLOR_RESET, acc.acc_Name);
            printf(COLOR_CYAN "\t\t\t Account Type    : %s\n" COLOR_RESET, acc.acc_Type);
            printf(COLOR_CYAN "\t\t\t Phone Number    : %s\n" COLOR_RESET, acc.Phone_Number);
            printf(COLOR_GREEN "\t\t\t Current Balance : %d BDT\n" COLOR_RESET, acc.acc_Balance);
            printf(COLOR_BLUE "\t\t\t---------------------------------------------------\n\n" COLOR_RESET);
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf(COLOR_RED "\n\t\t\t[!] Account ID %d not found!\n" COLOR_RESET, targetID);
    }

    system("pause");
}

void deleteAccount() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== DELETE ACCOUNT ===================\n\n" COLOR_RESET);

    int targetID, inputPin, found = 0;
    printf(COLOR_YELLOW "\t\t\tEnter Account ID to Delete: " COLOR_RESET);
    scanf("%d", &targetID);

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Database file not found.\n" COLOR_RESET);
        system("pause");
        return;
    }

    FILE *tempFp = fopen("temp.dat", "wb");
    if (tempFp == NULL) {
        printf(COLOR_RED "\n\t\t\t[!] Error creating temporary file.\n" COLOR_RESET);
        fclose(fp);
        system("pause");
        return;
    }

    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        if (acc.acc_ID == targetID) {
            found = 1;
            printf(COLOR_YELLOW "\t\t\tEnter Security PIN for Account %d: " COLOR_RESET, targetID);
            scanf("%d", &inputPin);

            if (acc.acc_Pin != inputPin) {
                printf(COLOR_RED "\n\t\t\t[!] Incorrect PIN! Deletion cancelled.\n" COLOR_RESET);
                fwrite(&acc, sizeof(Account), 1, tempFp);
                while (fread(&acc, sizeof(Account), 1, fp) == 1) {
                    fwrite(&acc, sizeof(Account), 1, tempFp);
                }
                break;
            }
            printf(COLOR_RED "\n\t\t\tAre you sure you want to delete account of %s? (1 = Yes / 0 = No): " COLOR_RESET, acc.acc_Name);
            int confirm;
            scanf("%d", &confirm);

            if (confirm == 1) {
                printf(COLOR_GREEN "\n\t\t\t[+] Account %d deleted successfully!\n" COLOR_RESET, targetID);
            } else {
                printf(COLOR_YELLOW "\n\t\t\t[-] Deletion cancelled.\n" COLOR_RESET);
                fwrite(&acc, sizeof(Account), 1, tempFp);
            }
        } else {
            fwrite(&acc, sizeof(Account), 1, tempFp);
        }
    }
    fclose(fp);
    fclose(tempFp);
    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
    } else {
        remove("temp.dat");
        printf(COLOR_RED "\n\t\t\t[!] Account ID %d not found!\n" COLOR_RESET, targetID);
    }

    system("pause");
}

void displayAllAccounts() {
    clearScreen();
    printLogo();
    slowPrint(5, COLOR_MAGENTA "\t\t\t=================== ALL ACCOUNTS (ADMIN VIEW) ===================\n\n" COLOR_RESET);

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf(COLOR_YELLOW "\t\t\tNo accounts exist in database yet.\n" COLOR_RESET);
        system("pause");
        return;
    }

    Account acc;
    int count = 0;

    // Alternating Row Colors
    const char *rowColors[] = {COLOR_CYAN, COLOR_GREEN, COLOR_YELLOW, COLOR_MAGENTA};
    int colorCount = 4;

    printf(COLOR_BOLD "\t%-8s | %-20s | %-10s | %-14s | %-12s\n" COLOR_RESET,
           "ID", "Holder Name", "Type", "Balance (BDT)", "Phone");
    printf(COLOR_BLUE "\t-----------------------------------------------------------------------\n" COLOR_RESET);

    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        const char *currentColor = rowColors[count % colorCount];

        printf("%s\t%-8d | %-20s | %-10s | %-14d | %-12s" COLOR_RESET "\n",
               currentColor, acc.acc_ID, acc.acc_Name, acc.acc_Type, acc.acc_Balance, acc.Phone_Number);
        count++;
    }

    fclose(fp);

    printf(COLOR_BLUE "\t-----------------------------------------------------------------------\n" COLOR_RESET);
    printf(COLOR_CYAN "\tTotal Registered Accounts: %d\n\n" COLOR_RESET, count);

    system("pause");
}