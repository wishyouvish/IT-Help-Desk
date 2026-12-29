/* priority.h : Priority Management, sorting and priority queue */
int priorityNo(char p[])
{
    int i;
    for (i = 0; i < 4; i++)
        if (strcmp(p, priorities[i]) == 0) return i;
    return 3;
}
void viewTickets(void)
{
    int order[MAX], i, j, temp, mode;
    mode = readChoice("1. By ticket ID  2. Priority queue", 1, 2);
    for (i = 0; i < ticketCount; i++) order[i] = i;
    if (mode == 2) {   /* bubble sort: Critical comes to the front */
        for (i = 0; i < ticketCount - 1; i++)
            for (j = 0; j < ticketCount - 1 - i; j++)
                if (priorityNo(tickets[order[j]].priority) >
                    priorityNo(tickets[order[j + 1]].priority)) {
                    temp = order[j]; order[j] = order[j + 1]; order[j + 1] = temp;
                }
    }
    for (i = 0; i < ticketCount; i++)   /* serve from front to rear */
        if (mode == 1 || isPending(order[i])) showTicket(&tickets[order[i]]);
    if (ticketCount == 0) printf("No tickets.\n");
}
void updatePriority(void)
{
    int i = askTicket();
    if (i < 0) return;
    printf("1.Critical 2.High 3.Medium 4.Low\n");
    strcpy(tickets[i].priority, priorities[readChoice("New priority", 1, 4) - 1]);
    saveAll();
    printf("Priority updated.\n");
}
