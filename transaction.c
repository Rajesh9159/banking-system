#include "banking.h"

static unsigned long transactionNumber = 1;

void addTransaction(Customer *customer, TransactionType type, double amount)
{
    Transaction *newTransaction;
    Transaction *temp;

    newTransaction = malloc(sizeof(Transaction));
    if (newTransaction == NULL)
    {
        printf("Unable to create transaction record.\n");
        return;
    }

    newTransaction->id = transactionNumber++;
    newTransaction->type = type;
    newTransaction->amount = amount;
    newTransaction->balance = customer->balance;
    getCurrentDate(newTransaction->date, sizeof(newTransaction->date));
    newTransaction->next = NULL;

    if (customer->transactions == NULL)
        customer->transactions = newTransaction;
    else
    {
        temp = customer->transactions;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newTransaction;
    }
}

void depositMoney(Customer *head)
{
    Customer *customer;
    double amount;

    customer = login(head);
    if (customer == NULL)
        return;

    amount = readAmount("Enter deposit amount: ");
    customer->balance += amount;
    addTransaction(customer, DEPOSIT, amount);

    printf("Amount deposited successfully.\n");
    printf("Current balance: %.2f\n", customer->balance);
}

void withdrawMoney(Customer *head)
{
    Customer *customer;
    double amount;

    customer = login(head);
    if (customer == NULL)
        return;

    amount = readAmount("Enter withdrawal amount: ");

    if (amount > customer->balance)
    {
        printf("Insufficient balance.\n");
        return;
    }

    customer->balance -= amount;
    addTransaction(customer, WITHDRAW, amount);

    printf("Amount withdrawn successfully.\n");
    printf("Current balance: %.2f\n", customer->balance);
}
