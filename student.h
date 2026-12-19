#ifndef STUDENT_H
#define STUDENT_H

#include "common.h"

/* ============================================================================
   MEMBER 1 (EBADOD AHMMED): STUDENT REGISTRATION, PROFILE & DEPARTMENT GROUPS
   ============================================================================ */

void student_register(void) {
    User u;
    char confirm[MAX_PASS];
    FILE *fp;

    printLine();
    printf("                 STUDENT REGISTRATION\n");
    printLine();

    safeField("Enter username: ", u.username, sizeof(u.username));
    if (usernameExists(u.username)) {
        printf("This username is already taken.\n");
        return;
    }

    safeField("Enter full name: ", u.fullName, sizeof(u.fullName));
    selectDepartment(u.department, sizeof(u.department));
    safeField("Enter student ID (8 digits): ", u.studentID, sizeof(u.studentID));

    if (!looksLikeDIUStudentID(u.studentID)) {
        printf("Student ID format does not look like a DIU ID.\n");
        printf("This is only a format check, not official verification.\n");
        return;
    }
    if (studentIDExists(u.studentID)) {
        printf("This student ID is already registered.\n");
        return;
    }

    safeField("Enter password: ", u.password, sizeof(u.password));
    safeField("Confirm password: ", confirm, sizeof(confirm));

    if (strcmp(u.password, confirm) != 0) {
        printf("Passwords do not match.\n");
        return;
    }

    snprintf(u.id, sizeof(u.id), "%d", nextNumericID(USERS_FILE, 0));
    fp = fopen(USERS_FILE, "a");
    if (!fp) {
        printf("Could not open users file.\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%s|%s|%s\n",
            u.id, u.username, u.password, u.studentID,
            u.fullName, u.department);
    fclose(fp);

    printf("\nRegistration successful! Your User ID is %s (%s).\n", u.id, u.department);
}

void student_viewProfile(void) {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[MAX_LINE];
    int found = 0;
    if (!fp) {
        printf("Cannot open users file.\n");
        return;
    }

    printLine();
    printf("                       MY PROFILE\n");
    printLine();

    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], u[MAX_NAME], p[MAX_PASS], sid[MAX_ID];
        char name[MAX_NAME], dept[MAX_NAME];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   id, u, p, sid, name, dept) == 6 &&
            strcmp(u, loggedInUser) == 0) {
            printf("User ID    : %s\n", id);
            printf("Username   : %s\n", u);
            printf("Full Name  : %s\n", name);
            printf("Department : %s\n", dept);
            printf("Student ID : %s\n", sid);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Profile not found.\n");
}

void student_editProfile(void) {
    FILE *in = fopen(USERS_FILE, "r");
    FILE *out = fopen("users_temp.txt", "w");
    char line[MAX_LINE];
    int found = 0;
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Could not open user data files.\n");
        return;
    }

    while (fgets(line, sizeof(line), in)) {
        char id[MAX_ID], u[MAX_NAME], p[MAX_PASS], sid[MAX_ID];
        char name[MAX_NAME], dept[MAX_NAME];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   id, u, p, sid, name, dept) == 6 &&
            strcmp(u, loggedInUser) == 0) {
            printf("Current name: %s\n", name);
            printf("Current department: %s\n", dept);
            safeField("New full name: ", name, sizeof(name));
            selectDepartment(dept, sizeof(dept));
            fprintf(out, "%s|%s|%s|%s|%s|%s\n", id, u, p, sid, name, dept);
            found = 1;
        } else {
            fputs(line, out);
        }
    }

    fclose(in);
    fclose(out);
    if (replaceFile("users_temp.txt", USERS_FILE) && found)
        printf("Profile updated successfully.\n");
    else if (!found)
        printf("Your profile was not found.\n");
}

void student_profileMenu(void) {
    int choice;
    do {
        printLine();
        printf("                       PROFILE MENU\n");
        printLine();
        printf("1. View My Profile\n");
        printf("2. Edit Profile\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: student_viewProfile(); break;
            case 2: student_editProfile(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void student_searchUser(void) {
    char key[MAX_NAME], keyLower[MAX_NAME];
    FILE *fp = fopen(USERS_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    safeField("Enter username or name to search: ", key, sizeof(key));
    toLowerStr(keyLower, key, sizeof(keyLower));

    if (!fp) {
        printf("Could not open users file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], user[MAX_NAME], pass[MAX_PASS], sid[MAX_ID];
        char name[MAX_NAME], dept[MAX_NAME];
        char userLower[MAX_NAME], nameLower[MAX_NAME];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   id, user, pass, sid, name, dept) == 6) {
            toLowerStr(userLower, user, sizeof(userLower));
            toLowerStr(nameLower, name, sizeof(nameLower));
            if (strstr(userLower, keyLower) != NULL || strstr(nameLower, keyLower) != NULL) {
                printf("Username: %s | Name: %s | Department: %s | ID: %s\n",
                       user, name, dept, sid);
                count++;
            }
        }
    }
    fclose(fp);
    if (!count) printf("No matching user found.\n");
}

void student_filterByDept(const char *targetDept) {
    char targetLower[MAX_NAME];
    FILE *fp = fopen(USERS_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    toLowerStr(targetLower, targetDept, sizeof(targetLower));

    if (!fp) {
        printf("Could not open users file.\n");
        return;
    }

    printLine();
    printf("Students in Department: %s\n", targetDept);
    printLine();
    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], user[MAX_NAME], pass[MAX_PASS], sid[MAX_ID];
        char name[MAX_NAME], dept[MAX_NAME], deptLower[MAX_NAME];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   id, user, pass, sid, name, dept) == 6) {
            toLowerStr(deptLower, dept, sizeof(deptLower));
            if (strstr(deptLower, targetLower) != NULL) {
                printf("Student ID: %-10s | Name: %-20s | Username: %-12s | Dept: %s\n",
                       sid, name, user, dept);
                count++;
            }
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("No students found in department '%s'.\n", targetDept);
    } else {
        printLine();
        printf("Total students found: %d\n", count);
    }
}

void student_searchByDepartment(void) {
    int choice;
    char customDept[MAX_NAME];

    printLine();
    printf("               SEARCH STUDENTS BY DEPARTMENT\n");
    printLine();
    printf("1. SWE   (Software Engineering)\n");
    printf("2. CSE   (Computer Science & Engineering)\n");
    printf("3. EEE   (Electrical & Electronic Engineering)\n");
    printf("4. NFE   (Nutrition & Food Engineering)\n");
    printf("5. TE    (Textile Engineering)\n");
    printf("6. ENG   (English)\n");
    printf("7. THM   (Tourism & Hospitality Management)\n");
    printf("8. BBA   (Business Administration)\n");
    printf("9. PHARM (Pharmacy)\n");
    printf("10. Search by Custom Keyword\n");

    choice = readInt("Choose department (1-10): ");
    if (choice >= 1 && choice <= (int)NUM_DIU_DEPTS) {
        student_filterByDept(DIU_DEPARTMENTS[choice - 1]);
    } else if (choice == 10) {
        safeField("Enter department keyword: ", customDept, sizeof(customDept));
        student_filterByDept(customDept);
    } else {
        printf("Invalid selection.\n");
    }
}

void student_viewGroupedByDepartment(void) {
    FILE *fp = fopen(USERS_FILE, "r");
    static User users[MAX_USERS];
    static char uniqueDepts[MAX_USERS][MAX_NAME];
    int deptCount = 0, userCount = 0;
    char line[MAX_LINE];
    int i, j;

    printLine();
    printf("               STUDENTS GROUPED BY DEPARTMENT\n");
    printLine();

    if (!fp) {
        printf("Could not open users file.\n");
        return;
    }

    for (i = 0; i < (int)NUM_DIU_DEPTS; i++) {
        strcpy(uniqueDepts[deptCount++], DIU_DEPARTMENTS[i]);
    }

    while (fgets(line, sizeof(line), fp) && userCount < MAX_USERS) {
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]|%59[^|]|%59[^\r\n]",
                   users[userCount].id, users[userCount].username,
                   users[userCount].password, users[userCount].studentID,
                   users[userCount].fullName, users[userCount].department) == 6) {
            int exists = 0;
            char currDeptLower[MAX_NAME];
            toLowerStr(currDeptLower, users[userCount].department, sizeof(currDeptLower));

            for (i = 0; i < deptCount; i++) {
                char savedLower[MAX_NAME];
                toLowerStr(savedLower, uniqueDepts[i], sizeof(savedLower));
                if (strcmp(savedLower, currDeptLower) == 0) {
                    exists = 1;
                    break;
                }
            }
            if (!exists && deptCount < MAX_USERS) {
                strcpy(uniqueDepts[deptCount++], users[userCount].department);
            }
            userCount++;
        }
    }
    fclose(fp);

    if (userCount == 0) {
        printf("No registered students found.\n");
        return;
    }

    for (i = 0; i < deptCount; i++) {
        char groupLower[MAX_NAME];
        int groupMembers = 0;
        toLowerStr(groupLower, uniqueDepts[i], sizeof(groupLower));

        printf("\n=== Department: %s ===\n", uniqueDepts[i]);
        for (j = 0; j < userCount; j++) {
            char userDeptLower[MAX_NAME];
            toLowerStr(userDeptLower, users[j].department, sizeof(userDeptLower));
            if (strcmp(groupLower, userDeptLower) == 0) {
                printf("  - %s (@%s) | Student ID: %s\n",
                       users[j].fullName, users[j].username, users[j].studentID);
                groupMembers++;
            }
        }
        if (groupMembers == 0) {
            printf("  (No registered students yet)\n");
        } else {
            printf("  [Subtotal: %d student(s)]\n", groupMembers);
        }
    }
    printLine();
    printf("Total Departments Listed: %d | Total Students: %d\n", deptCount, userCount);
}

void student_departmentMenu(void) {
    int choice;
    do {
        printLine();
        printf("                 DEPARTMENT GROUPS & SEARCH\n");
        printLine();
        printf("1. View All Students Grouped by Department (SWE, CSE, EEE, NFE, TE, ENG, THM, BBA, PHARM)\n");
        printf("2. Search / Filter Students by Department\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: student_viewGroupedByDepartment(); break;
            case 2: student_searchByDepartment(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

/* Standalone runner for student.c */
void student_run(void) {
    int choice;
    char username[MAX_NAME], password[MAX_PASS];

    printLine();
    printf("           STUDENT MODULE (STANDALONE TEST)\n");
    printLine();
    printf("1. Student Registration\n");
    printf("2. Student Login\n");
    printf("0. Exit\n");

    choice = readInt("Choose an option: ");
    if (choice == 1) {
        student_register();
        pauseScreen();
        return;
    } else if (choice != 2) {
        return;
    }

    safeField("Username: ", username, sizeof(username));
    safeField("Password: ", password, sizeof(password));
    if (!authenticateUser(username, password)) {
        printf("\nIncorrect username or password.\n");
        pauseScreen();
        return;
    }
    strcpy(loggedInUser, username);

    do {
        printLine();
        printf("          STUDENT MODULE (@%s)\n", loggedInUser);
        printLine();
        printf("1. Profile Menu\n");
        printf("2. Search User\n");
        printf("3. Department Groups & Search\n");
        printf("0. Logout\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: student_profileMenu(); break;
            case 2: student_searchUser(); pauseScreen(); break;
            case 3: student_departmentMenu(); break;
            case 0: loggedInUser[0] = '\0'; break;
            default: printf("Invalid choice.\n"); pauseScreen();
        }
    } while (choice != 0);
}

#endif /* STUDENT_H */
