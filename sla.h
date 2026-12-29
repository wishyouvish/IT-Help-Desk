/* sla.h : SLA Management and Escalation */
long responseLimit[4] = {15, 30, 240, 1440};     /* minutes */
long resolveLimit[4] = {120, 240, 1440, 4320};   /* 1 business day = 24 hours */
void slaReport(void)
{
    int i, p, breach = 0;
    long now = (long)time(NULL), response, resolution;
    for (i = 0; i < ticketCount; i++) {
        p = priorityNo(tickets[i].priority);
        /* if not yet assigned or resolved, count time till now */
        response = now;
        if (tickets[i].assigned > 0) response = tickets[i].assigned;
        response = (response - tickets[i].created) / 60;
        resolution = now;
        if (tickets[i].resolved > 0) resolution = tickets[i].resolved;
        resolution = (resolution - tickets[i].created) / 60;
        if (response > responseLimit[p] || resolution > resolveLimit[p]) {
            breach++;
            if (isPending(i)) tickets[i].escalated = 1;   /* escalation */
            printf("HD-%d %s: response %ld min, resolution %ld min\n",
                   tickets[i].ticket_id, tickets[i].priority, response, resolution);
            if (tickets[i].escalated) printf("   ESCALATED\n");
        }
    }
    printf("Total SLA breaches: %d\n", breach);
    saveAll();
}
