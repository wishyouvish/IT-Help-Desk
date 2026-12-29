/* reports.h : Reports, Ticket History and Feedback */
void reports(void)
{
    int i, j, count, open = 0, closed = 0, pending = 0, urgent = 0, solved = 0;
    long minutes = 0;
    for (i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].status, "Open") == 0) open++;
        if (strcmp(tickets[i].status, "Closed") == 0) closed++;
        if (isPending(i)) pending++;
        if (priorityNo(tickets[i].priority) <= 1) urgent++;
        if (tickets[i].resolved) {
            solved++;
            minutes += (tickets[i].resolved - tickets[i].created) / 60;
        }
    }
    printf("Total: %d  Open: %d  Closed: %d  Pending: %d\n", ticketCount, open, closed, pending);
    printf("Critical and High: %d\n", urgent);
    if (solved) printf("Average resolution time: %ld minutes\n", minutes / solved);
    printf("\nCategory-wise:\n");
    for (i = 0; i < 10; i++) {
        count = 0;
        for (j = 0; j < ticketCount; j++)
            if (strcmp(tickets[j].category, categories[i]) == 0) count++;
        printf("%-26s %d\n", categories[i], count);
    }
    printf("\nTechnician-wise:\n");
    workload();
}
void employeeHistory(void)
{
    int i, found = 0, id = readInt("Employee ID");
    for (i = 0; i < ticketCount; i++)
        if (tickets[i].employee_id == id) { showTicket(&tickets[i]); found = 1; }
    if (!found) printf("No history.\n");
}
void feedback(void)
{
    int i = askTicket();
    if (i < 0) return;
    if (isPending(i)) { printf("Ticket is not resolved yet.\n"); return; }
    tickets[i].rating = readChoice("Rating (1-5)", 1, 5);
    readText("Comments", tickets[i].comments, 80);
    saveAll();
    printf("Thank you.\n");
}
