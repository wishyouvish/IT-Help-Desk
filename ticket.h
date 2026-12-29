/* ticket.h : Ticket Management, Issue Categorization, Search */
void showTicket(struct Ticket *t)
{
    int e = findEmployee(t->employee_id), tech = findUser(t->technician_id);
    printf("\nHD-%d  [%s]  Priority: %s\n", t->ticket_id, t->status, t->priority);
    if (t->escalated) printf("** ESCALATED **\n");
    printf("Employee  : %d\n", t->employee_id);
    if (e >= 0) printf("Name      : %s\n", users[e].name);
    printf("Category  : %s   Date: %s\n", t->category, t->date);
    printf("Problem   : %s\n", t->description);
    if (tech >= 0) printf("Technician: %s\n", users[tech].name);
    else printf("Technician: Not assigned\n");
    printf("Diagnosis : %s\n", t->troubleshooting);
    printf("Resolution: %s\n", t->resolution);
    if (t->rating > 0) printf("Feedback  : %d/5 %s\n", t->rating, t->comments);
}
int askTicket(void)
{
    int i, id = readInt("Ticket ID");
    for (i = 0; i < ticketCount; i++)
        if (tickets[i].ticket_id == id) return i;
    printf("Ticket not found.\n");
    return -1;
}
void createTicket(void)
{
    struct Ticket t;
    int i;
    time_t now = time(NULL);
    if (ticketCount == MAX) { printf("Ticket list is full.\n"); return; }
    t.technician_id = 0;
    t.rating = 0;
    t.escalated = 0;
    t.assigned = 0;
    t.resolved = 0;
    strcpy(t.troubleshooting, "");
    strcpy(t.resolution, "");
    strcpy(t.comments, "");
    t.employee_id = readInt("Employee ID");
    if (findEmployee(t.employee_id) < 0) { printf("Register this employee first.\n"); return; }
    for (i = 0; i < 10; i++) printf("%d. %s\n", i + 1, categories[i]);
    strcpy(t.category, categories[readChoice("Category", 1, 10) - 1]);
    readText("Problem description", t.description, 200);
    printf("1.Critical 2.High 3.Medium 4.Low\n");
    strcpy(t.priority, priorities[readChoice("Priority", 1, 4) - 1]);
    strcpy(t.status, "Open");
    strftime(t.date, 20, "%d-%m-%Y", localtime(&now));
    t.created = (long)now;
    t.ticket_id = 1001;
    if (ticketCount > 0) t.ticket_id = tickets[ticketCount - 1].ticket_id + 1;
    tickets[ticketCount++] = t;
    saveAll();
    printf("Ticket HD-%d created.\n", t.ticket_id);
}
void searchTicket(void)
{
    int i, id, found = 0;
    if (readChoice("Search by 1. Ticket ID  2. Employee ID", 1, 2) == 2) {
        id = readInt("Employee ID");
        for (i = 0; i < ticketCount; i++)
            if (tickets[i].employee_id == id) { showTicket(&tickets[i]); found = 1; }
        if (!found) printf("No tickets found.\n");
        return;
    }
    i = askTicket();
    if (i < 0) return;
    showTicket(&tickets[i]);
    if (loginRole == 1 && readInt("Delete this ticket? (1 = yes, 0 = no)") == 1) {
        for (; i < ticketCount - 1; i++) tickets[i] = tickets[i + 1];
        ticketCount--;
        saveAll();
        printf("Ticket deleted.\n");
    }
}
