
#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_SIZE 50
#define ADDRESS_SIZE 100
#define PHONE_SIZE 20
#define EMAIL_SIZE 60
#define DATE_SIZE 20
#define DATA_FILE "bank_data.dat"
#define OPENING_BALANCE 1000.0

#define ACCOUNT_PREFIX 2026

typedef enum
{
    SAVINGS = 1,
    CURRENT = 2
} AccountType;

typedef enum
{
    DEPOSIT = 1,
    WITHDRAW = 2
} TransactionType;

typedef struct Transaction
{
    unsigned long id;
    TransactionType type;
    double amount;
    double balance;
    char date[30];
    struct Transaction *next;
} Transaction;

typedef struct Customer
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
    Transaction *transactions;
    struct Customer *next;
} Customer;

/* input.c */
void readText(const char *message, char *value, int size);
int readNumber(const char *message, int min, int max);
double readAmount(const char *message);
int readYesNo(const char *message);
void pauseScreen(void);
void getCurrentDate(char *date, int size);

/* accounts.c */
void createAccount(Customer **head);
void updateAccount(Customer *head);
void deleteAccount(Customer **head);
Customer *login(Customer *head);
Customer *findAccount(Customer *head, unsigned long accountNumber);
void freeTransactions(Transaction *head);
void freeCustomers(Customer *head);

/* display.c */
void viewAccount(Customer *head);
void viewAllAccounts(Customer *head);
void viewHistory(Customer *head);

/* transaction.c */
void depositMoney(Customer *head);
void withdrawMoney(Customer *head);
void addTransaction(Customer *customer, TransactionType type, double amount);

/* storage.c */
void saveData(Customer *head);
void loadData(Customer **head);

#endif
