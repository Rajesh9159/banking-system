#include "banking.h"

void viewAccount(Customer *head)
{
    Customer *customer = login(head);

    if (customer == NULL)
        return;

    printf("\n--------- ACCOUNT DETAILS ---------\n");
    printf("Account number : %lu\n", customer->accountNumber);
    printf("Name           : %s\n", customer->name);
    printf("Address        : %s\n", customer->address);
    printf("Phone          : %s\n", customer->phone);
    printf("Email          : %s\n", customer->email);
    printf("Date of birth  : %s\n", customer->dob);
    printf("Account type   : %s\n",
           customer->accountType == SAVINGS ? "Savings" : "Current");
    printf("Balance        : %.2f\n", customer->balance);
    printf("Opening date   : %s\n", customer->openingDate);
    printf("PIN            : ****\n");
}

void viewAllAccounts(Customer *head)
{
    int count = 0;

    if (head == NULL)
    {
        printf("No accounts available.\n");
        return;
    }

    printf("\n%-12s %-20s %-12s %-12s\n",
           "Account No", "Name", "Type", "Balance");
    printf("------------------------------------------------------------\n");

    while (head != NULL)
    {
        printf("%-12lu %-20s %-12s %-12.2f\n",
               head->accountNumber,
               head->name,
               head->accountType == SAVINGS ? "Savings" : "Current",
               head->balance);

        count++;
        head = head->next;
    }

    printf("\nTotal accounts: %d\n", count);
}

void viewHistory(Customer *head)
{
    Customer *customer;
    Transaction *temp;

    customer = login(head);
    if (customer == NULL)
        return;

    if (customer->transactions == NULL)
    {
        printf("No transaction history available.\n");
        return;
    }

    printf("\n---------------- TRANSACTION HISTORY ----------------\n");
    printf("%-10s %-12s %-12s %-12s %s\n",
           "ID", "Type", "Amount", "Balance", "Date");

    temp = customer->transactions;

    while (temp != NULL)
    {
        printf("%-10lu %-12s %-12.2f %-12.2f %s\n",
               temp->id,
               temp->type == DEPOSIT ? "Deposit" : "Withdraw",
               temp->amount,
               temp->balance,
               temp->date);

        temp = temp->next;
    }
}
