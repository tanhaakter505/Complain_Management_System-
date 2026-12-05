#include "common.h"

void changePriority() {
    int i = askComplaint();
    if (i == -1) return;

    printf("New Priority (1.Low 2.Medium 3.High): ");
    int p = getNumber();

    if (p < 1 || p > 3) {
        printf("Invalid Priority!\n");
        return;
    }
    complaints[i].priority = p;
    printf("Priority Changed To %s!\n", priorityText[p]);
}

void rejectComplaint() {
    int i = askComplaint();
    if (i == -1) return;

    if (complaints[i].status != 0) {
        printf(RED"Only Pending complaint can be rejected!\n"RESET);
        return;
    }

    printf("Reason For Rejection: ");
    scanf(" %99[^\n]", complaints[i].remark);
    complaints[i].status = 5;

    char msg[200];
    sprintf(msg, "Your complaint %d was REJECTED. Reason: %s", complaints[i].id, complaints[i].remark);
    addNotification(complaints[i].userEmail, msg);
    printf("Complaint Rejected!\n");
}

void overdueList() {
    int found = 0;

    printf("\n--- OVERDUE COMPLAINTS (older than %d seconds) ---\n", OVERDUE_SECONDS);
    for (int i = 0; i < totalComplaints; i++) {
        int age = (int)difftime(time(NULL), complaints[i].createdAt);
        if (complaints[i].status <= 2 && age > OVERDUE_SECONDS) {
            printComplaint(i, 0);
            printf("Waiting For : %d seconds\n", age);
            found = 1;
        }
    }
    if (found == 0)
        printf(RED"No overdue complaints. Good job!\n"RESET);
}

void closeComplaint() {
    int i = askComplaint();
    if (i == -1) return;

    if (complaints[i].status != 3) {
        printf(RED"Only Resolved complaint can be closed!\n"RESET);
        return;
    }

    complaints[i].status = 4;

    char msg[200];
    sprintf(msg, "Your complaint %d is now CLOSED.", complaints[i].id);
    addNotification(complaints[i].userEmail, msg);
    printf("Complaint Closed!\n");
}

void escalatedList() {
    int found = 0;
    printf("\n--- ESCALATED COMPLAINTS ---\n");
    for (int i = 0; i < totalComplaints; i++) {
        if (complaints[i].escalated == 1 && complaints[i].status <= 2) {
            printComplaint(i, 0);
            found = 1;
        }
    }
    if (found == 0)
        printf(RED"No escalated complaints!\n"RESET);
}

void assignComplaint() {
    int i = askComplaint();
    if (i == -1) return;

    if (complaints[i].status > 2) {
        printf("This complaint is already finished!\n");
        return;
    }
    if (showStaffList() == 0) return;

    printf("Enter Staff Number: ");
    int s = getNumber();

    if (s < 0 || s >= totalUsers || users[s].status != 1 ||
        strcmp(users[s].role, "Support Staff") != 0) {
        printf("Invalid Staff Number!\n");
        return;
    }

    strcpy(complaints[i].staffEmail, users[s].email);
    complaints[i].status = 1;
    complaints[i].escalated = 0;

    char msg[200];
    sprintf(msg, "New complaint %d assigned to you.", complaints[i].id);
    addNotification(users[s].email, msg);
    sprintf(msg, "Your complaint %d is assigned to a staff.", complaints[i].id);
    addNotification(complaints[i].userEmail, msg);

    printf("Complaint Assigned To %s!\n", users[s].name);
}
