#ifndef ALUMNI_H
#define ALUMNI_H

#include "feed.h"

/* ============================================================================
   MEMBER 3 (PART A): DIU ALUMNI CONNECT & MENTORSHIP MODULE
   ============================================================================ */

int alumni_isRegistered(const char *username) {
    FILE *fp = fopen(ALUMNI_FILE, "r");
    char line[MAX_LINE], id[MAX_ID], u[MAX_NAME];
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%39[^|]|%59[^|]", id, u) == 2 &&
            strcmp(u, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void alumni_registerMentor(void) {
    FILE *ufp, *afp;
    char line[MAX_LINE];
    char id[MAX_ID], u[MAX_NAME], p[MAX_PASS], sid[MAX_ID], name[MAX_NAME], dept[MAX_NAME];
    char gradYear[10], company[MAX_NAME], role[MAX_NAME];
    int foundUser = 0, alumniID;

    printLine();
    printf("                REGISTER AS DIU ALUMNI MENTOR\n");
    printLine();

    if (alumni_isRegistered(loggedInUser)) {
        printf("You are already listed in the DIU Alumni Directory.\n");
        return;
    }

    ufp = fopen(USERS_FILE, "r");
    if (!ufp) {
        printf("Could not open users file.\n");
        return;
    }
    while (fgets(line, sizeof(line), ufp)) {
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   id, u, p, sid, name, dept) == 6 &&
            strcmp(u, loggedInUser) == 0) {
            foundUser = 1;
            break;
        }
    }
    fclose(ufp);

    if (!foundUser) {
        printf("User record not found.\n");
        return;
    }

    printf("Listing profile for: %s (%s)\n", name, dept);
    safeField("Graduation Year (e.g., 2024): ", gradYear, sizeof(gradYear));
    safeField("Current Company / Organization: ", company, sizeof(company));
    safeField("Current Job Role / Position: ", role, sizeof(role));

    alumniID = nextNumericID(ALUMNI_FILE, 0);
    afp = fopen(ALUMNI_FILE, "a");
    if (!afp) {
        printf("Could not open alumni file.\n");
        return;
    }

    fprintf(afp, "%d|%s|%s|%s|%s|%s|%s\n",
            alumniID, loggedInUser, name, dept, gradYear, company, role);
    fclose(afp);

    printf("\nThank you! You are now listed as a DIU Alumni Mentor (ID: %d).\n", alumniID);
}

void alumni_viewDirectory(void) {
    FILE *fp = fopen(ALUMNI_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    printLine();
    printf("                  DIU ALUMNI DIRECTORY\n");
    printLine();

    if (!fp) {
        printf("No alumni records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        Alumni a;
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%59[^|]|%9[^|]|%59[^|]|%59[^\r\n]",
                   a.id, a.username, a.fullName, a.department,
                   a.gradYear, a.company, a.role) == 7) {
            printf("Alumni ID  : %s\n", a.id);
            printf("Name       : %s (@%s)\n", a.fullName, a.username);
            printf("Department : %s (Batch/Grad: %s)\n", a.department, a.gradYear);
            printf("Position   : %s at %s\n", a.role, a.company);
            printLine();
            count++;
        }
    }
    fclose(fp);

    if (count == 0) printf("No alumni mentors registered yet.\n");
    else printf("Total Alumni Mentors: %d\n", count);
}

void alumni_search(void) {
    char key[MAX_NAME], keyLower[MAX_NAME];
    FILE *fp = fopen(ALUMNI_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    printLine();
    printf("                     SEARCH ALUMNI\n");
    printLine();
    safeField("Search by Department (SWE/CSE/EEE/NFE/TE/ENG/THM), Company, or Role: ", key, sizeof(key));
    toLowerStr(keyLower, key, sizeof(keyLower));

    if (!fp) {
        printf("Could not open alumni file.\n");
        return;
    }

    printLine();
    while (fgets(line, sizeof(line), fp)) {
        Alumni a;
        char deptL[MAX_NAME], compL[MAX_NAME], roleL[MAX_NAME], nameL[MAX_NAME];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%59[^|]|%9[^|]|%59[^|]|%59[^\r\n]",
                   a.id, a.username, a.fullName, a.department,
                   a.gradYear, a.company, a.role) == 7) {
            toLowerStr(deptL, a.department, sizeof(deptL));
            toLowerStr(compL, a.company, sizeof(compL));
            toLowerStr(roleL, a.role, sizeof(roleL));
            toLowerStr(nameL, a.fullName, sizeof(nameL));

            if (strstr(deptL, keyLower) != NULL ||
                strstr(compL, keyLower) != NULL ||
                strstr(roleL, keyLower) != NULL ||
                strstr(nameL, keyLower) != NULL) {
                printf("Name: %s (@%s) | Dept: %s (%s)\n",
                       a.fullName, a.username, a.department, a.gradYear);
                printf("Role: %s at %s\n", a.role, a.company);
                printLine();
                count++;
            }
        }
    }
    fclose(fp);

    if (!count) printf("No matching alumni found for '%s'.\n", key);
}

void alumni_connectMentor(void) {
    char alumniUsername[MAX_NAME];
    printLine();
    printf("               SEND MENTORSHIP REQUEST\n");
    printLine();
    safeField("Enter Alumni username (from directory): ", alumniUsername, sizeof(alumniUsername));

    if (!alumni_isRegistered(alumniUsername)) {
        printf("'%s' is not registered in the Alumni Directory.\n", alumniUsername);
        return;
    }
    feed_sendMessageTo(alumniUsername);
}

void alumni_menu(void) {
    int choice;
    do {
        printLine();
        printf("                 ALUMNI CONNECT & MENTORSHIP\n");
        printLine();
        printf("1. View All DIU Alumni\n");
        printf("2. Search Alumni (by Dept, Company, or Role)\n");
        printf("3. Message / Connect with an Alumni\n");
        printf("4. Register Myself as Alumni Mentor\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: alumni_viewDirectory(); break;
            case 2: alumni_search(); break;
            case 3: alumni_connectMentor(); break;
            case 4: alumni_registerMentor(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

/* Standalone runner for alumni.c */
void alumni_run(void) {
    char username[MAX_NAME], password[MAX_PASS];

    printLine();
    printf("            ALUMNI MODULE (STANDALONE TEST)\n");
    printLine();
    safeField("Username: ", username, sizeof(username));
    safeField("Password: ", password, sizeof(password));
    if (!authenticateUser(username, password)) {
        printf("\nIncorrect username or password.\n");
        pauseScreen();
        return;
    }
    strcpy(loggedInUser, username);
    alumni_menu();
    loggedInUser[0] = '\0';
}

#endif /* ALUMNI_H */
