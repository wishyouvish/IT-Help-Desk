/* assign.h : Ticket Assignment */
void assignTicket(void)
{
    int i, u;
    printf("Unassigned tickets:\n");
    for (i = 0; i < ticketCount; i++)
        if (tickets[i].technician_id == 0)
            printf("HD-%d %s (%s)\n", tickets[i].ticket_id, tickets[i].category, tickets[i].priority);
    printf("Technicians:\n");
    workload();
    i = askTicket();
    if (i < 0) return;
    if (!isPending(i)) { printf("Ticket is already resolved.\n"); return; }
    u = findUser(readInt("Technician user ID"));
    if (u < 0 || users[u].role != 3) { printf("Not a technician.\n"); return; }
    tickets[i].technician_id = users[u].user_id;   /* also used to reassign */
    if (tickets[i].assigned == 0) tickets[i].assigned = (long)time(NULL);
    if (strcmp(tickets[i].status, "Open") == 0) strcpy(tickets[i].status, "Assigned");
    saveAll();
    printf("Ticket assigned.\n");
}
