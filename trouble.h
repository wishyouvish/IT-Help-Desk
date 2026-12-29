/* trouble.h : Status, Troubleshooting and Resolution */
/* handles menu 8, 9, 10 and 11: Open > Assigned > In Progress > Resolved > Closed */
void changeStage(int option)
{
    struct Ticket *t;
    int i = askTicket();
    if (i < 0) return;
    t = &tickets[i];
    if (option == 8 && strcmp(t->status, "Assigned") == 0) {
        strcpy(t->status, "In Progress");
    } else if (option == 9 && t->technician_id != 0 && isPending(i)) {
        readText("Diagnosis and steps taken", t->troubleshooting, 150);
        strcpy(t->status, "In Progress");
    } else if (option == 10 && strcmp(t->status, "In Progress") == 0) {
        readText("Solution", t->resolution, 150);
        strcpy(t->status, "Resolved");
        t->resolved = (long)time(NULL);
    } else if (option == 11 && strcmp(t->status, "Resolved") == 0) {
        strcpy(t->status, "Closed");
    } else {
        printf("Not allowed while status is %s.\n", t->status);
        printf("Order: Assign (6) > Start (8/9) > Resolve (10) > Close (11)\n");
        return;
    }
    saveAll();
    printf("Status is now %s.\n", t->status);
}
