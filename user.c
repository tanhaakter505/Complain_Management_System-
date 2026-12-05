#include "common.h"

void forgotPassword() {

    char email[100];
    char answer[50];
    char newPass[50];
    char confirmPass[50];

    printf(RED"\n--- FORGOT PASSWORD ---\n"RESET);

    printf(BLUE"Enter Gmail: "RESET);
    scanf("%99s", email);

    int found = findUser(email);

    if (found == -1) {
        printf(RED"Gmail Not Found!\n"RESET);
        return;
    }

    printf(GREEN"Security Question: What is your favorite color?\n"RESET);
    readPassword(GREEN"Enter Answer"RESET, answer);

    if (!checkPassword(answer, users[found].security_answer)) {
        printf(RED"Wrong Security Answer!\n"RESET);
        return;
    }

    printf(GREEN"Security Answer Verified!\n"RESET);

    readPassword(GREEN"Enter New Password"RESET, newPass);
    readPassword(GREEN"Confirm New Password"RESET, confirmPass);

    if (strcmp(newPass, confirmPass) != 0) {
        printf(RED"Password Does Not Match!\n"RESET);
        return;
    }

    encryptPassword(newPass, users[found].password);
    users[found].failed_attempts = 0;
    users[found].lock_until = 0;
    users[found].reset_count++;

    printf("Password Reset Successful!\n");
}

void userDashboard(int u) {
    int choice;

    while (1) {
        printf(BLUE"\n===== USER DASHBOARD (%s) =====\n"RESET, users[u].name);
        printf("1.  Submit Complaint\n");
        printf("2.  My Complaints\n");
        printf("3.  Track Complaint\n");
        printf("4.  Edit Complaint\n");
        printf("5.  Cancel Complaint\n");
        printf("6.  Rate & Feedback\n");
        printf("7.  Reopen Complaint\n");
        printf("8.  Me Too (Support Others)\n");
        printf("9.  Send Reminder\n");
        printf("10. My Statistics\n");
        printf("11. Notifications\n");
        printf("12. Change Password\n");
        printf("13. Logout\n");
        printf(BLUE"Enter Choice: "RESET);
        choice = getNumber();

        switch (choice) {
            case 1:  submitComplaint(u); break;
            case 2:  myComplaints(u); break;
            case 3:  trackComplaint(u); break;
            case 4:  editComplaint(u); break;
            case 5:  cancelComplaint(u); break;
            case 6:  rateComplaint(u); break;
            case 7:  reopenComplaint(u); break;
            case 8:  meTooVote(u); break;
            case 9:  sendReminder(u); break;
            case 10: userStats(u); break;
            case 11: showNotifications(users[u].email); break;
            case 12: changePassword(u); break;
            case 13: saveAll(); return;
            default: printf(RED"Invalid Choice!\n"RESET);
        }
        saveAll();   // prottek kaj er por CSV te save
    }
}

void registration() {

    if (totalUsers >= MAX) {
        printf(RED"User limit reached!\n"RESET);
        return;
    }

    struct User x;
    char pass[50];
    char answer[50];

    printf(MAGENTA"\n****--- REGISTRATION ---****\n"RESET);

    printf(BLUE"Enter Name: "RESET);
    scanf(" %49s", x.name);

    printf(BLUE"Enter Gmail: "RESET);
    scanf("%99s", x.email);

    if (validGmail(x.email) == 0) {
        printf(YELLOW"Only Gmail is allowed!\n"RESET);
        return;
    }

    if (strcmp(x.email, "admin@gmail.com") == 0) {   // admin er email onno keu nite parbe na
        printf(RED"This email is reserved!\n"RESET);
        return;
    }

    if (findUser(x.email) != -1) {   // age theke registered kina
        printf(RED"Email already registered!\n"RESET);
        return;
    }

    readPassword(GREEN"Enter Password"RESET, pass);
    encryptPassword(pass, x.password);        // encrypt kore save

    printf(GREEN"\nSelect Role:\n"RESET);
    printf(BLUE"1. User\n"RESET);
    printf(BLUE"2. Support Staff\n"RESET);
    printf(BLUE"3. Department Manager\n"RESET);

    int choice = getNumber();

    if (choice == 1)
        strcpy(x.role, "User");
    else if (choice == 2)
        strcpy(x.role, "Support Staff");
    else if (choice == 3)
        strcpy(x.role, "Department Manager");
    else {
        printf(RED"Invalid Role!\n"RESET);
        return;
    }

    printf("Security Question: What is your favorite color?\n");
    readPassword(GREEN"Enter Security Question Answer"RESET, answer);
    encryptPassword(answer, x.security_answer);
    printf(GREEN"Security Question Answer Saved!\n"RESET);

    x.reset_count = 0;
    x.status = 0;   // Pending, admin approve korle 1 hobe
    x.failed_attempts = 0;
    x.lock_until = 0;

    users[totalUsers] = x;
    totalUsers++;

    printf(GREEN"\nRegistration Successful!\n"RESET);
    printf(GREEN"Waiting for Admin Approval.\n"RESET);
}

int validGmail(char emailname[]) {
    int len = strlen(emailname);

    if (len < 11) {   // gmail er minimum length 11
        return 0;
    }

    if (strcmp(emailname + len - 10, "@gmail.com") == 0) {   // sheshe @gmail.com ache kina
        return 1;
    }
    else {
        return 0;
    }
}
