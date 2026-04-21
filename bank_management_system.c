#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    FILE *fp = fopen("accounts.dat", "ab");
    struct Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Name: ");
    scanf(" %[^
]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

void displayAccounts() {
    FILE *fp = fopen("accounts.dat", "rb");
    struct Account acc;

    printf("\n--- All Accounts ---\n");

    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("Acc No: %d | Name: %s | Balance: %.2f\n",
               acc.accNo, acc.name, acc.balance);
    }

    fclose(fp);
}

void deposit() {
    FILE *fp = fopen("accounts.dat", "rb+");
    struct Account acc;
    int accNo;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);

            acc.balance += amount;

            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("Deposit successful!\n");
            fclose(fp);
            return;
        }
    }

    printf("Account not found!\n");
    fclose(fp);
}

void withdraw() {
    FILE *fp = fopen("accounts.dat", "rb+");
    struct Account acc;
    int accNo;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);

            if (acc.balance >= amount) {
                acc.balance -= amount;

                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);

                printf("Withdrawal successful!\n");
            } else {
                printf("Insufficient balance!\n");
            }

            fclose(fp);
            return;
        }
    }

    printf("Account not found!\n");
    fclose(fp);
}

void searchAccount() {
    FILE *fp = fopen("accounts.dat", "rb");
    struct Account acc;
    int accNo;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Found!\nAcc No: %d\nName: %s\nBalance: %.2f\n",
                   acc.accNo, acc.name, acc.balance);
            fclose(fp);
            return;
        }
    }

    printf("Account not found!\n");
    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Deposit\n");
        printf("4. Withdraw\n");
        printf("5. Search Account\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAccounts(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: searchAccount(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
