#include "common.h"

void editComplaint(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }
    if (complaints[i].status != 0) {
        printf(RED"Only Pending complaint can be edited!\n"RESET);
        return;
    }

    printf(BLUE"New Title: "RESET);
    scanf(" %49[^\n]", complaints[i].title);
    printf(BLUE"New Description: "RESET);
    scanf(" %99[^\n]", complaints[i].description);
    printf(GREEN"Complaint Updated!\n"RESET);
}

void userStats(int u) {
    int total = 0;
    int count[6] = {0, 0, 0, 0, 0, 0};

    for (int i = 0; i < totalComplaints; i++) {
        if (isMyComplaint(i, u)) {
            total++;
            count[complaints[i].status]++;
        }
    }

    printf(BLUE"\n--- MY STATISTICS ---\n"RESET);
    printf(YELLOW"Total Complaints : %d\n"RESET, total);
    for (int s = 0; s < 6; s++)
        printf("%-12s     : %d\n", statusText[s], count[s]);
}

void rateComplaint(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }
    if (complaints[i].status != 3 && complaints[i].status != 4) {
        printf(RED"You can rate only Resolved or Closed complaint!\n"RESET);
        return;
    }
    if (complaints[i].rating > 0) {
        printf(RED"You already rated this complaint!\n"RESET);
        return;
    }

    printf(BLUE"Rating (1 to 5): "RESET);
    int r = getNumber();
    if (r < 1 || r > 5) {
        printf(RED"Invalid Rating!\n"RESET);
        return;
    }

    printf(BLUE"Feedback: "RESET);
    scanf(" %49[^\n]", complaints[i].feedback);
    complaints[i].rating = r;
    printf(GREEN"Thank You For Your Feedback!\n"RESET);
}

void cancelComplaint(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }
    if (complaints[i].status != 0) {
        printf(RED"Only Pending complaint can be cancelled!\n"RESET);
        return;
    }

    removeComplaint(i);
    printf(GREEN"Complaint Cancelled!\n"RESET);
}

void meTooVote(int u) {
    int found = 0;

    printf(BLUE"\n--- PUBLIC COMPLAINTS ---\n"RESET);
    for (int i = 0; i < totalComplaints; i++) {
        if (complaints[i].anonymous == 0 && complaints[i].status <= 2 && !isMyComplaint(i, u)) {
            printComplaint(i, 1);
            found = 1;
        }
    }
    if (found == 0) {
        printf(RED"No public complaints!\n"RESET);
        return;
    }

    int i = askComplaint();
    if (i == -1) return;

    if (complaints[i].anonymous == 1 || complaints[i].status > 2 || isMyComplaint(i, u)) {
        printf(RED"You can not vote for this complaint!\n"RESET);
        return;
    }
    if (complaints[i].voters[u] == 1) {
        printf(RED"You already voted!\n"RESET);
        return;
    }

    complaints[i].voters[u] = 1;
    complaints[i].meToo++;
    printf(GREEN"Vote Added! Total Votes: %d\n"RESET, complaints[i].meToo);

    // 3 ta vote hole priority barbe
    if (complaints[i].meToo % 3 == 0 && complaints[i].priority < 3) {
        complaints[i].priority++;
        printf(GREEN"Priority increased to %s!\n"RESET, priorityText[complaints[i].priority]);
    }
}

void sendReminder(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }
    if (complaints[i].status > 2) {
        printf(RED"This complaint is already finished!\n"RESET);
        return;
    }

    int age = (int)difftime(time(NULL), complaints[i].createdAt);   // koy second hoyese

    if (age < OVERDUE_SECONDS) {
        printf(RED"Not overdue yet. Wait %d more seconds.\n"RESET, OVERDUE_SECONDS - age);
        return;
    }


    complaints[i].escalated = 1;
    char msg[200];
    sprintf(msg, "REMINDER: Complaint %d (%s) is overdue!", complaints[i].id, complaints[i].title);
    notifyRole("Department Manager", msg);
    printf(GREEN"Reminder sent to the Manager!\n"RESET);
}

void reopenComplaint(int u) {
    int i = askComplaint();
    if (i == -1) return;

    if (!isMyComplaint(i, u)) {
        printf(RED"This is not your complaint!\n"RESET);
        return;
    }
    if (complaints[i].status != 3 && complaints[i].status != 4) {
        printf(RED"Only Resolved or Closed complaint can be reopened!\n"RESET);
        return;
    }

    complaints[i].rating = 0;
    strcpy(complaints[i].feedback, "");

    if (strlen(complaints[i].staffEmail) > 0) {
        complaints[i].status = 1;   // ager staff er kache abar jabe
        char msg[200];
        sprintf(msg, "Complaint %d was REOPENED by the user.", complaints[i].id);
        addNotification(complaints[i].staffEmail, msg);
    }
    else {
        complaints[i].status = 0;
    }

    printf(GREEN"Complaint Reopened!\n"RESET);
}
