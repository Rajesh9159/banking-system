#include "banking.h"

#define FILE_MARKER 20261127

typedef struct
{
    unsigned long accountNumber;
    int pin;
    char name[NAME_SIZE];
    char address[ADDRESS_SIZE];
    char phone[PHONE_SIZE];
    char email[EMAIL_SIZE];
    char dob[DATE_SIZE];
    AccountType accountType;
    double balance;
    char openingDate[30];
} CustomerData;

typedef struct
{
    unsigned long id;
    TransactionType type;
    double amount;
    double balance;
    char date[30];
} TransactionData;

void saveData(Customer *head)
{
    FILE *fp;
    CustomerData customerData;
    TransactionData transactionData;
    Customer *customer;
    Transaction *transaction;
    int marker = FILE_MARKER;
    int count = 0;
    int transactionCount;

    fp = fopen("bank_data.tmp", "wb");
    if (fp == NULL)
    {
        printf("Unable to save data.\n");
        return;
    }

    customer = head;
    while (customer != NULL)
    {
        count++;
        customer = customer->next;
    }

    fwrite(&marker, sizeof(marker), 1, fp);
    fwrite(&count, sizeof(count), 1, fp);

    customer = head;
    while (customer != NULL)
    {
        memset(&customerData, 0, sizeof(customerData));

        customerData.accountNumber = customer->accountNumber;
        customerData.pin = customer->pin;
        strcpy(customerData.name, customer->name);
        strcpy(customerData.address, customer->address);
        strcpy(customerData.phone, customer->phone);
        strcpy(customerData.email, customer->email);
        strcpy(customerData.dob, customer->dob);
        customerData.accountType = customer->accountType;
        customerData.balance = customer->balance;
        strcpy(customerData.openingDate, customer->openingDate);

        fwrite(&customerData, sizeof(customerData), 1, fp);

        transactionCount = 0;
        transaction = customer->transactions;
        while (transaction != NULL)
        {
            transactionCount++;
            transaction = transaction->next;
        }

        fwrite(&transactionCount, sizeof(transactionCount), 1, fp);

        transaction = customer->transactions;
        while (transaction != NULL)
        {
            transactionData.id = transaction->id;
            transactionData.type = transaction->type;
            transactionData.amount = transaction->amount;
            transactionData.balance = transaction->balance;
            strcpy(transactionData.date, transaction->date);

            fwrite(&transactionData, sizeof(transactionData), 1, fp);
            transaction = transaction->next;
        }

        customer = customer->next;
    }

    if (fclose(fp) == 0 && rename("bank_data.tmp", DATA_FILE) == 0)
        printf("Data saved successfully.\n");
    else
        printf("Error while saving data.\n");
}

void loadData(Customer **head)
{
    FILE *fp;
    int marker;
    int count;
    int i;
    int j;
    int transactionCount;
    CustomerData customerData;
    TransactionData transactionData;
    Customer *customer;
    Customer *lastCustomer = NULL;
    Transaction *transaction;
    Transaction *lastTransaction;
    unsigned long maxTransactionId = 0;

    fp = fopen(DATA_FILE, "rb");
    if (fp == NULL)
        return;

    if (fread(&marker, sizeof(marker), 1, fp) != 1 ||
        marker != FILE_MARKER ||
        fread(&count, sizeof(count), 1, fp) != 1 ||
        count < 0 || count > 100000)
    {
        printf("Invalid data file. Starting with an empty list.\n");
        fclose(fp);
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (fread(&customerData, sizeof(customerData), 1, fp) != 1 ||
            fread(&transactionCount, sizeof(transactionCount), 1, fp) != 1 ||
            transactionCount < 0 || transactionCount > 100000)
        {
            printf("Data file is damaged. Some data could not be loaded.\n");
            break;
        }

        customer = calloc(1, sizeof(Customer));
        if (customer == NULL)
            break;

        customer->accountNumber = customerData.accountNumber;
        customer->pin = customerData.pin;
        strcpy(customer->name, customerData.name);
        strcpy(customer->address, customerData.address);
        strcpy(customer->phone, customerData.phone);
        strcpy(customer->email, customerData.email);
        strcpy(customer->dob, customerData.dob);
        customer->accountType = customerData.accountType;
        customer->balance = customerData.balance;
        strcpy(customer->openingDate, customerData.openingDate);

        if (*head == NULL)
            *head = customer;
        else
            lastCustomer->next = customer;

        lastCustomer = customer;
        lastTransaction = NULL;

        for (j = 0; j < transactionCount; j++)
        {
            if (fread(&transactionData, sizeof(transactionData), 1, fp) != 1)
                break;

            transaction = calloc(1, sizeof(Transaction));
            if (transaction == NULL)
                break;

            transaction->id = transactionData.id;
            transaction->type = transactionData.type;
            transaction->amount = transactionData.amount;
            transaction->balance = transactionData.balance;
            strcpy(transaction->date, transactionData.date);

            if (customer->transactions == NULL)
                customer->transactions = transaction;
            else
                lastTransaction->next = transaction;

            lastTransaction = transaction;

            if (transaction->id > maxTransactionId)
                maxTransactionId = transaction->id;
        }
    }

    fclose(fp);
    (void)maxTransactionId;
}
