/* tech.h : Technician workload */
void workload(void)
{
    int i, j, total, pending;
    for (i = 0; i < userCount; i++) {
        if (users[i].role != 3) continue;
        total = pending = 0;
        for (j = 0; j < ticketCount; j++)
            if (tickets[j].technician_id == users[i].user_id) {
                total++;
                if (isPending(j)) pending++;
            }
        printf("Technician %d %s : total %d, pending %d\n",
               users[i].user_id, users[i].name, total, pending);
    }
}
