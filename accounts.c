
#include "banking.h"

static unsigned long makeAccountNumber(void)
{
    return (unsigned long)ACCOUNT_PREFIX * 1000000UL +
           (unsigned long)(rand() % 1000000);
}

static int makePin(void)
{
    return 1000 + rand() % 9000;
}

Customer *findAccount(Customer *head, unsigned long accountNumber)
{
    while (head != NULL)
    {
        if (head->accountNumber == accountNumber)
            return head;

        head = head->next;
    }

    return NULL;
}

Customer *login(Customer *head)
{
    char line[50];
    unsigned long accountNumber;
    int pin;
    char extra;
    Customer *customer;

    printf("Enter account number: ");
    if (fgets(line, sizeof(line), stdin) == NULL ||
        sscanf(line, "%lu %c", &accountNumber, &extra) != 1)
    {
        printf("Invalid account number or PIN.\n");
        return NULL;
    }

    pin = readNumber("Enter 4-digit PIN: ", 1000, 9999);

    customer = findAccount(head, accountNumber);

    if (customer == NULL || customer->pin != pin)
    {
        printf("Invalid account number or PIN.\n");
        return NULL;
    }

    return customer;
}

void createAccount(Customer **head)
{
    Customer *customer;
    Customer *temp;
    unsigned long number;

    customer = calloc(1, sizeof(Customer));

    if (customer == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    do
    {
        number = makeAccountNumber();

    } while (findAccount(*head, number) != NULL);

    customer->accountNumber = number;
    customer->pin = makePin();

    readText("Enter customer name: ", customer->name, NAME_SIZE);
    readText("Enter address: ", customer->address, ADDRESS_SIZE);
    readText("Enter phone number: ", customer->phone, PHONE_SIZE);
    readText("Enter email: ", customer->email, EMAIL_SIZE);
    readText("Enter date of birth (DD-MM-YYYY): ", customer->dob, DATE_SIZE);

    printf("Account type:\n1. Savings\n2. Current\n");

    customer->accountType = (AccountType)readNumber("Enter choice: ", 1, 2);

    customer->balance = OPENING_BALANCE;

    getCurrentDate(customer->openingDate, sizeof(customer->openingDate));

    customer->next = NULL;

    if (*head == NULL)
        *head = customer;
    else
    {
        temp = *head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = customer;
    }

    addTransaction(customer, DEPOSIT, OPENING_BALANCE);

    printf("\nAccount created successfully!\n");
    printf("Account number: %lu\n", customer->accountNumber);
    printf("PIN: %d\n", customer->pin);
    printf("Opening balance: %.2f\n", customer->balance);
    printf("Remember your PIN. It will not be displayed again.\n");
}

void updateAccount(Customer *head)
{
    Customer *customer;
    int choice;

    customer = login(head);

    if (customer == NULL)
        return;

    while (1)
    {
        printf("\n--- UPDATE ACCOUNT ---\n");
        printf("1. Name\n2. Address\n3. Phone\n4. Email\n");
        printf("5. Date of birth\n6. Account type\n0. Back\n");

        choice = readNumber("Enter choice: ", 0, 6);

        switch (choice)
        {
            case 1:
                readText("Enter new name: ", customer->name, NAME_SIZE);
                break;

            case 2:
                readText("Enter new address: ", customer->address, ADDRESS_SIZE);
                break;

            case 3:
                readText("Enter new phone: ", customer->phone, PHONE_SIZE);
                break;

            case 4:
                readText("Enter new email: ", customer->email, EMAIL_SIZE);
                break;

            case 5:
                readText("Enter new date of birth: ", customer->dob, DATE_SIZE);
                break;

            case 6:
                printf("1. Savings\n2. Current\n");
                customer->accountType = (AccountType)readNumber("Enter type: ", 1, 2);
                break;

            case 0:
                return;
        }

        printf("Account details updated successfully.\n");
    }
}

void deleteAccount(Customer **head)
{
    Customer *customer;
    Customer *temp;
    Customer *previous = NULL;

    customer = login(*head);

    if (customer == NULL)
        return;

    if (!readYesNo("Are you sure you want to delete this account? (Y/N): "))
    {
        printf("Deletion cancelled.\n");
        return;
    }

    temp = *head;

    while (temp != NULL && temp != customer)
    {
        previous = temp;
        temp = temp->next;
    }

    if (previous == NULL)
        *head = customer->next;
    else
        previous->next = customer->next;

    freeTransactions(customer->transactions);
    free(customer);

    printf("Account deleted successfully.\n");
}

void freeTransactions(Transaction *head)
{
    Transaction *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void freeCustomers(Customer *head)
{
    Customer *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        freeTransactions(temp->transactions);
        free(temp);
    }
}
