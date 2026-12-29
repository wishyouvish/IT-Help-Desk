/* main.c : main menu. Keep the #include lines in this order. */
#include "common.h"
#include "file.h"
#include "user.h"
#include "ticket.h"
#include "tech.h"
#include "assign.h"
#include "priority.h"
#include "trouble.h"
#include "asset.h"
#include "sla.h"
#include "reports.h"

int main(void)
{
    int choice;
    char dummy[5];
    loadAll();
    do {
        printf("\n========================================\n");
        printf("   IT HELP DESK MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf(" 1. Register New User\n 2. View User Details\n 3. Create Support Ticket\n");
        printf(" 4. View All Tickets\n 5. Search Ticket\n 6. Assign Ticket to Technician\n");
        printf(" 7. Update Ticket Priority\n 8. Update Ticket Status\n");
        printf(" 9. Record Troubleshooting Details\n10. Resolve Support Ticket\n");
        printf("11. Close Support Ticket\n12. Manage IT Assets\n13. View Technician Workload\n");
        printf("14. Generate SLA Report\n15. Generate Ticket Reports\n");
        printf("16. View Employee Ticket History\n17. Submit Feedback\n18. Admin Login\n 0. Exit\n");
        choice = readInt("Enter Your Choice");
        switch (choice) {
            case 1: registerUser(); break;
            case 2: viewUsers(); break;
            case 3: createTicket(); break;
            case 4: viewTickets(); break;
            case 5: searchTicket(); break;
            case 6: if (allowed(2)) assignTicket(); break;
            case 7: if (allowed(2)) updatePriority(); break;
            case 8:
            case 9:
            case 10: if (allowed(3)) changeStage(choice); break;
            case 11: if (allowed(4)) changeStage(choice); break;
            case 12: if (allowed(2)) manageAssets(); break;
            case 13: workload(); break;
            case 14: slaReport(); break;
            case 15: reports(); break;
            case 16: employeeHistory(); break;
            case 17: feedback(); break;
            case 18: login(); break;
            case 0: printf("Goodbye.\n"); break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 0) readText("\nPress Enter to continue", dummy, 5);
    } while (choice != 0);
    return 0;
}
