#include "common.h"

void addRemark(int s) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isAssignedToMe(i, s)) {
        printf(RED"This complaint is not assigned to you!\n"RESET);
        return;
    }

    printf(BLUE"Write Reply For User: "RESET);
    scanf(" %99[^\n]", complaints[i].remark);

    char msg[200];
    sprintf(msg, "New reply on your complaint %d.", complaints[i].id);
    addNotification(complaints[i].userEmail, msg);
    printf("Reply Saved!\n");
}

void staffSearch(int s) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isAssignedToMe(i, s)) {
        printf(RED"This complaint is not assigned to you!\n"RESET);
        return;
    }
    printComplaint(i, 1);
}

void resolveComplaint(int s) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isAssignedToMe(i, s)) {
        printf(RED"This complaint is not assigned to you!\n"RESET);
        return;
    }
    if (complaints[i].status != 1 && complaints[i].status != 2) {
        printf(RED"This complaint is not active!\n"RESET);
        return;
    }

    printf(BLUE"Resolution Remark: "RESET);
    scanf(" %99[^\n]", complaints[i].remark);

    complaints[i].status = 3;
    complaints[i].escalated = 0;

    char msg[200];
    sprintf(msg, "Your complaint %d is RESOLVED. Please give a rating.", complaints[i].id);
    addNotification(complaints[i].userEmail, msg);
    printf("Complaint Resolved!\n");
}

void escalateToManager(int s) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isAssignedToMe(i, s)) {
        printf(RED"This complaint is not assigned to you!\n"RESET);
        return;
    }
    if (complaints[i].status != 1 && complaints[i].status != 2) {
        printf(RED"This complaint is not active!\n"RESET);
        return;
    }

    complaints[i].escalated = 1;

    char msg[200];
    sprintf(msg, "Staff %s needs help on complaint %d.", users[s].name, complaints[i].id);
    notifyRole("Department Manager", msg);
    printf("Escalated To Manager!\n");
}

void startWork(int s) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isAssignedToMe(i, s)) {
        printf(RED"This complaint is not assigned to you!\n"RESET);
        return;
    }
    if (complaints[i].status != 1) {
        printf(RED"Only Assigned complaint can be started!\n"RESET);
        return;
    }

    complaints[i].status = 2;

    char msg[200];
    sprintf(msg, "Work started on your complaint %d.", complaints[i].id);
    addNotification(complaints[i].userEmail, msg);
    printf("Status changed to In Progress!\n");
}
