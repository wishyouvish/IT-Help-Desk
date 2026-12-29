/* common.h : structures, global data, input and search functions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX 30

struct User {
    int user_id, employee_id, role;   /* 1 Admin 2 IT Manager 3 Technician 4 Employee */
    char name[50], department[30], email[50], mobile[15], password[20];
};
struct Ticket {
    int ticket_id, employee_id, technician_id;
    char category[30], description[200], priority[10], status[15], date[20];
    char troubleshooting[150], resolution[150], comments[80];
    int rating, escalated;
    long created, assigned, resolved;   /* time in seconds, used for SLA */
};
struct Asset {
    int asset_id, employee_id;
    char asset_name[40], asset_type[20], serial_no[30], department[30];
    char purchase_date[12], warranty[12], status[20];
};

struct User users[MAX];
struct Ticket tickets[MAX];
struct Asset assets[MAX];
int userCount = 0, ticketCount = 0, assetCount = 0;
int loginRole = 0;   /* 0 means nobody is logged in */

char roles[4][20] = {"Administrator", "IT Manager", "IT Technician", "Employee"};
char categories[10][30] = {"Hardware problem", "Software installation", "Network connectivity",
    "Printer problem", "Email problem", "Operating system problem", "Password reset",
    "Antivirus and security", "Database problem", "Application error"};
char priorities[4][10] = {"Critical", "High", "Medium", "Low"};

/* reads one line of text, spaces allowed */
void readText(char msg[], char text[], int size)
{
    char line[256];
    int length;
    printf("%s: ", msg);
    if (fgets(line, 256, stdin) == NULL) exit(0);
    length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') line[length - 1] = '\0';
    if (strlen(line) >= size) line[size - 1] = '\0';
    strcpy(text, line);
}
int readInt(char msg[])
{
    char text[20];
    readText(msg, text, 20);
    return atoi(text);   /* converts text to number */
}
int readChoice(char msg[], int low, int high)
{
    int n;
    do {
        n = readInt(msg);
    } while (n < low || n > high);
    return n;
}
/* searching: returns the position in the array, or -1 */
int findUser(int id)
{
    int i;
    for (i = 0; i < userCount; i++)
        if (users[i].user_id == id) return i;
    return -1;
}
int findEmployee(int empId)
{
    int i;
    for (i = 0; i < userCount; i++)
        if (users[i].employee_id == empId) return i;
    return -1;
}
/* 1 if the ticket is not yet resolved or closed */
int isPending(int i)
{
    if (strcmp(tickets[i].status, "Resolved") == 0) return 0;
    if (strcmp(tickets[i].status, "Closed") == 0) return 0;
    return 1;
}
