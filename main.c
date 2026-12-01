#include "banking.h"

static void showMenu(void)
{
    printf("\n========== BANKING MANAGEMENT SYSTEM ==========\n");
    printf("1. Create new account\n");
    printf("2. Update account details\n");
    printf("3. Delete account\n");
    printf("4. View an account\n");
    printf("5. Deposit money\n");
    printf("6. Withdraw money\n");
    printf("7. View all accounts\n");
    printf("8. Transaction history\n");
    printf("9. Save data\n");
    printf("0. Exit\n");
    printf("===============================================\n");
}

int main(void)
{
    Customer *head = NULL;
    int choice;

    srand((unsigned int)time(NULL));
    loadData(&head);

    while (1)
    {
        showMenu();
        choice = readNumber("Enter your choice: ", 0, 9);

        switch (choice)
        {
            case 1:
                createAccount(&head);
                break;
            case 2:
                updateAccount(head);
                break;
            case 3:
                deleteAccount(&head);
                break;
            case 4:
                viewAccount(head);
                break;
            case 5:
                depositMoney(head);
                break;
            case 6:
                withdrawMoney(head);
                break;
            case 7:
                viewAllAccounts(head);
                break;
            case 8:
                viewHistory(head);
                break;
            case 9:
                saveData(head);
                break;
            case 0:
                saveData(head);
                freeCustomers(head);
                printf("Thank you for using the banking system.\n");
                return 0;
        }

        if (choice != 0)
            pauseScreen();
    }
}
