#include "common.h"

void adminDashboard() {

    int choice;

    while (1) {

        printf(MAGENTA"\n===== ADMIN DASHBOARD =====\n"RESET);
        printf("1.  Registration Approval\n");
        printf("2.  Password Reset History\n");
        printf("3.  View All Users\n");
        printf("4.  Block / Unblock User\n");
        printf("5.  Unlock Account\n");
        printf("6.  System Statistics\n");
        printf("7.  View All Complaints\n");
        printf("8.  Delete Complaint\n");
        printf("9.  Broadcast Notice\n");
        printf("10. Search User\n");
        printf("11. Logout\n");

        printf("Enter Choice: ");
        choice = getNumber();

        switch (choice) {
            case 1:  adminApproval(); break;
            case 2:  viewResetHistory(); break;
            case 3:  viewAllUsers(); break;
            case 4:  blockUnblockUser(); break;
            case 5:  unlockAccount(); break;
            case 6:  systemStats(); break;
            case 7:  viewAllComplaints(); break;
            case 8:  deleteComplaint(); break;
            case 9:  broadcastNotice(); break;
            case 10: searchUser(); break;
            case 11: saveAll(); return;
            default: printf("Invalid Choice!\n");
        }
        saveAll();
    }
}

void searchUser() {
    char key[50];
    int found = 0;

    printf(BLUE"Enter Name or Email To Search: "RESET);
    scanf("%49s", key);

    for (int i = 0; i < totalUsers; i++) {
        if (strstr(users[i].name, key) != NULL || strstr(users[i].email, key) != NULL) {
            printf("%-10s %-25s %-20s %s\n",
                   users[i].name, users[i].email, users[i].role, userStatusText[users[i].status]);
            found = 1;
        }
    }
    if (found == 0)
        printf(RED"No user found!\n"RESET);
}
