#include "common.h"

void deleteComplaint() {
    int i = askComplaint();
    if (i == -1) return;

    removeComplaint(i);
    printf(GREEN"Complaint Deleted!\n"RESET);
}

void broadcastNotice() {
    char text[100];
    char msg[200];

    printf(BLUE"Write Notice For Everyone: "RESET);
    scanf(" %99[^\n]", text);

    sprintf(msg, "ADMIN NOTICE: %s", text);

    for (int i = 0; i < totalUsers; i++) {
        if (users[i].status == 1)
            addNotification(users[i].email, msg);
    }
    printf(GREEN"Notice Sent To All Users!\n"RESET);
}

void viewAllComplaints() {
    printf("\n--- ALL COMPLAINTS ---\n");
    if (totalComplaints == 0) {
        printf(RED"No complaints yet!\n"RESET);
        return;
    }
    for (int i = 0; i < totalComplaints; i++)
        printComplaint(i, 0);
}
