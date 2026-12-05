#include "common.h"

void myComplaints(int u) {
    int found = 0;
    printf(BLUE"\n--- MY COMPLAINTS ---\n"RESET);
    for (int i = 0; i < totalComplaints; i++) {
        if (isMyComplaint(i, u)) {
            printComplaint(i, 0);
            found = 1;
        }
    }
    if (found == 0)
        printf(RED"You have no complaints!\n"RESET);
}

void submitComplaint(int u) {
    if (totalComplaints >= MAX_COMPLAINTS) {
        printf("Complaint limit reached!\n");
        return;
    }

    struct Complaint c;

    printf(GREEN"\n--- SUBMIT COMPLAINT ---\n");

    printf(GREEN"Enter Title: "RESET);
    scanf(" %49[^\n]", c.title);

    printf(BLUE"Enter Description: "RESET);
    scanf(" %99[^\n]", c.description);

    printf(YELLOW"Category: 1.Technical 2.Billing 3.Service 4.Facility 5.Other\n"RESET);
    printf(BLUE"Choose: "RESET);
    int cat = getNumber();
    if (cat < 1 || cat > 5)
        cat = 5;                  // vul dile "Other"
    c.category = cat - 1;

    printf(YELLOW"Priority (1.Low 2.Medium 3.High): "RESET);
    c.priority = getNumber();
    if (c.priority < 1 || c.priority > 3)
        c.priority = 2;           // vul dile Medium

    printf(BLUE"Submit Anonymously? (1.Yes 0.No): "RESET);
    int a = getNumber();
    if (a == 1)
        c.anonymous = 1;
    else
        c.anonymous = 0;

    c.id = nextComplaintId;
    nextComplaintId++;
    strcpy(c.userEmail, users[u].email);
    strcpy(c.staffEmail, "");
    strcpy(c.remark, "");
    strcpy(c.feedback, "");
    c.status = 0;
    c.rating = 0;
    c.meToo = 0;
    c.escalated = 0;
    c.createdAt = time(NULL);
    for (int k = 0; k < MAX; k++)
        c.voters[k] = 0;

    complaints[totalComplaints] = c;
    totalComplaints++;

    printf(GREEN"Complaint Submitted! Your Complaint ID: %d\n"RESET, c.id);
}

void trackComplaint(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }

    int s = complaints[i].status;

    printf("\nTimeline of Complaint %d\n", complaints[i].id);
    printf("[X] 1. Submitted\n");

    if (s == 5) {
        printf("[X] 2. Rejected -> %s\n", complaints[i].remark);
        return;
    }

    if (s >= 1) printf("[X]"); else printf("[ ]");
    printf(" 2. Assigned to Staff\n");

    if (s >= 2) printf("[X]"); else printf("[ ]");
    printf(" 3. In Progress\n");

    if (s >= 3) printf("[X]"); else printf("[ ]");
    printf(" 4. Resolved\n");

    if (s >= 4) printf("[X]"); else printf("[ ]");
    printf(" 5. Closed\n");
}
