/*
 * Bank Account Management System using Structures and Files
 * Amounts are whole rupees. Records are kept in accounts.dat.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "accounts.dat"
#define NAME_SIZE 50
#define MAX_AMOUNT 1000000L       /* largest single transaction */
#define MAX_BALANCE 1000000000L   /* largest balance per account */

typedef struct {
    int number;
    char name[NAME_SIZE];
    long balance;
} Account;

/* Reads one line of input. Closes the program if input ends. */
void readLine(char *text, int size)
{
    int c;

    if (fgets(text, size, stdin) == NULL) {
        printf("\nInput closed.\n");
        exit(0);
    }
    if (strchr(text, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    text[strcspn(text, "\n")] = '\0';
}

/* Asks until the user types a whole number from min to max. */
long readNumber(const char *prompt, long min, long max)
{
    char text[40], *end;
    long value;

    while (1) {
        printf("%s", prompt);
        readLine(text, sizeof(text));
        value = strtol(text, &end, 10);
        if (end != text && *end == '\0' && value >= min && value <= max)
            return value;
        printf("Enter a whole number from %ld to %ld.\n", min, max);
    }
}

/* Looks for an account. Returns 1 and stores its position if found. */
int findAccount(int number, Account *acc, long *position)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    long pos = 0;

    if (fp == NULL)
        return 0;

    while (fread(acc, sizeof(Account), 1, fp) == 1) {
        if (acc->number == number) {
            if (position != NULL)
                *position = pos;
            fclose(fp);
            return 1;
        }
        pos = ftell(fp);
    }
    fclose(fp);
    return 0;
}

/* Overwrites the record at the given position. Returns 1 on success. */
int saveAccount(const Account *acc, long position)
{
    FILE *fp = fopen(DATA_FILE, "rb+");
    int ok;

    if (fp == NULL)
        return 0;

    ok = fseek(fp, position, SEEK_SET) == 0 &&
         fwrite(acc, sizeof(Account), 1, fp) == 1;
    if (fclose(fp) != 0)
        ok = 0;
    return ok;
}

/* Asks for an account number and loads that account. */
int askAccount(const char *prompt, Account *acc, long *position)
{
    int number = (int)readNumber(prompt, 1, 999999);

    if (!findAccount(number, acc, position)) {
        printf("Account not found.\n");
        return 0;
    }
    return 1;
}

void createAccount(void)
{
    Account acc, temp;
    FILE *fp;

    memset(&acc, 0, sizeof(acc));
    acc.number = (int)readNumber("Enter new account number: ", 1, 999999);
    if (findAccount(acc.number, &temp, NULL)) {
        printf("Account number already exists.\n");
        return;
    }

    printf("Enter account holder name: ");
    readLine(acc.name, sizeof(acc.name));
    if (strspn(acc.name, " \t") == strlen(acc.name)) {
        printf("Name cannot be empty.\n");
        return;
    }
    acc.balance = readNumber("Enter opening amount (Rs): ", 0, MAX_AMOUNT);

    fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) {
        printf("Unable to open the data file.\n");
        return;
    }
    if (fwrite(&acc, sizeof(Account), 1, fp) == 1)
        printf("Account created successfully.\n");
    else
        printf("Unable to save the account.\n");
    fclose(fp);
}

void deposit(void)
{
    Account acc;
    long position, amount;

    if (!askAccount("Enter account number: ", &acc, &position))
        return;

    amount = readNumber("Enter amount to deposit (Rs): ", 1, MAX_AMOUNT);
    if (acc.balance + amount > MAX_BALANCE) {
        printf("Balance limit exceeded.\n");
        return;
    }
    acc.balance += amount;

    if (saveAccount(&acc, position))
        printf("Deposit successful. Balance: Rs %ld\n", acc.balance);
    else
        printf("Unable to update the account.\n");
}

void withdraw(void)
{
    Account acc;
    long position, amount;

    if (!askAccount("Enter account number: ", &acc, &position))
        return;

    amount = readNumber("Enter amount to withdraw (Rs): ", 1, MAX_AMOUNT);
    if (amount > acc.balance) {
        printf("Insufficient balance.\n");
        return;
    }
    acc.balance -= amount;

    if (saveAccount(&acc, position))
        printf("Withdrawal successful. Balance: Rs %ld\n", acc.balance);
    else
        printf("Unable to update the account.\n");
}

void transferMoney(void)
{
    Account from, to;
    long fromPos, toPos, amount;

    if (!askAccount("Enter sender account number: ", &from, &fromPos))
        return;
    if (!askAccount("Enter receiver account number: ", &to, &toPos))
        return;
    if (from.number == to.number) {
        printf("Sender and receiver must be different.\n");
        return;
    }

    amount = readNumber("Enter amount to transfer (Rs): ", 1, MAX_AMOUNT);
    if (amount > from.balance) {
        printf("Insufficient balance.\n");
        return;
    }
    if (to.balance + amount > MAX_BALANCE) {
        printf("Receiver balance limit exceeded.\n");
        return;
    }
    from.balance -= amount;
    to.balance += amount;

    if (!saveAccount(&from, fromPos)) {
        printf("Transfer failed.\n");
        return;
    }
    if (!saveAccount(&to, toPos)) {
        from.balance += amount;           /* give the money back */
        saveAccount(&from, fromPos);
        printf("Transfer failed.\n");
        return;
    }
    printf("Transfer successful. Sender balance: Rs %ld\n", from.balance);
}

void searchAccount(void)
{
    Account acc;

    if (!askAccount("Enter account number: ", &acc, NULL))
        return;

    printf("\nAccount Number : %d\n", acc.number);
    printf("Holder Name    : %s\n", acc.name);
    printf("Balance        : Rs %ld\n", acc.balance);
}

void displayAll(void)
{
    Account acc;
    FILE *fp = fopen(DATA_FILE, "rb");

    if (fp == NULL) {
        printf("No accounts available.\n");
        return;
    }

    printf("\n%-10s %-25s %12s\n", "ACC NO", "NAME", "BALANCE (Rs)");
    printf("-------------------------------------------------\n");
    while (fread(&acc, sizeof(Account), 1, fp) == 1)
        printf("%-10d %-25s %12ld\n", acc.number, acc.name, acc.balance);
    fclose(fp);
}

int main(void)
{
    int choice;

    do {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer Money\n");
        printf("5. Search Account\n");
        printf("6. Display All Accounts\n");
        printf("7. Exit\n");

        choice = (int)readNumber("Enter your choice: ", 1, 7);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: transferMoney(); break;
            case 5: searchAccount(); break;
            case 6: displayAll(); break;
            case 7: printf("Thank you. Program closed.\n"); break;
        }
    } while (choice != 7);

    return 0;
}
