#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Database Files */
#define USERS_FILE    "users.txt"
#define POSTS_FILE    "posts.txt"
#define LIKES_FILE    "likes.txt"
#define COMMENTS_FILE "comments.txt"
#define MESSAGES_FILE "messages.txt"
#define PRODUCTS_FILE "products.txt"
#define ALUMNI_FILE   "alumni.txt"

/* Capacities */
#define MAX_LINE  1200
#define MAX_TEXT  1200
#define MAX_NAME  60
#define MAX_PASS  60
#define MAX_ID    40
#define MAX_POSTS 250
#define MAX_USERS 500

/* Official DIU Departments */
static const char *DIU_DEPARTMENTS[] = {
    "SWE", "CSE", "EEE", "NFE", "TE", "ENG", "THM", "BBA", "PHARM"
};
#define NUM_DIU_DEPTS (sizeof(DIU_DEPARTMENTS) / sizeof(DIU_DEPARTMENTS[0]))

/* Core Data Structures */
typedef struct {
    char id[MAX_ID];
    char username[MAX_NAME];
    char password[MAX_PASS];
    char studentID[MAX_ID];
    char fullName[MAX_NAME];
    char department[MAX_NAME];
} User;

typedef struct {
    char id[MAX_ID];
    char user[MAX_NAME];
    char content[MAX_LINE];
} Post;

typedef struct {
    char id[MAX_ID];
    char username[MAX_NAME];
    char fullName[MAX_NAME];
    char department[MAX_NAME];
    char gradYear[10];
    char company[MAX_NAME];
    char role[MAX_NAME];
} Alumni;

/* Active Session Username */
static char loggedInUser[MAX_NAME] = "";

/* ---------- Shared Utility Functions ---------- */

void trimNewline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

void readLine(const char *prompt, char *out, size_t size) {
    int ch;
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) {
        out[0] = '\0';
        return;
    }
    if (strchr(out, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    trimNewline(out);
}

int readInt(const char *prompt) {
    char buffer[80];
    char *end;
    long value;
    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);
        while (*end && isspace((unsigned char)*end)) end++;
        if (buffer[0] != '\0' && *end == '\0') return (int)value;
        printf("Please enter a valid number.\n");
    }
}

void safeField(const char *prompt, char *out, size_t size) {
    while (1) {
        readLine(prompt, out, size);
        if (out[0] == '\0') {
            printf("This field cannot be empty.\n");
        } else if (strchr(out, '|') != NULL) {
            printf("The character | is not allowed. Please try again.\n");
        } else {
            return;
        }
    }
}

void selectDepartment(char *out, size_t size) {
    int choice;
    while (1) {
        printf("\nSelect DIU Department:\n");
        printf("  1. SWE   (Software Engineering)\n");
        printf("  2. CSE   (Computer Science & Engineering)\n");
        printf("  3. EEE   (Electrical & Electronic Engineering)\n");
        printf("  4. NFE   (Nutrition & Food Engineering)\n");
        printf("  5. TE    (Textile Engineering)\n");
        printf("  6. ENG   (English)\n");
        printf("  7. THM   (Tourism & Hospitality Management)\n");
        printf("  8. BBA   (Business Administration)\n");
        printf("  9. PHARM (Pharmacy)\n");
        printf(" 10. Other Department\n");

        choice = readInt("Choose department (1-10): ");
        if (choice >= 1 && choice <= (int)NUM_DIU_DEPTS) {
            strncpy(out, DIU_DEPARTMENTS[choice - 1], size - 1);
            out[size - 1] = '\0';
            return;
        } else if (choice == 10) {
            safeField("Enter department short code (e.g., MCT, CIS, LAW): ", out, size);
            return;
        } else {
            printf("Invalid selection. Please choose a number from 1 to 10.\n");
        }
    }
}

void pauseScreen(void) {
    char temp[8];
    readLine("\nPress Enter to continue...", temp, sizeof(temp));
}

void printLine(void) {
    printf("------------------------------------------------------------\n");
}

void toLowerStr(char *dest, const char *src, size_t size) {
    size_t i = 0;
    while (src[i] != '\0' && i < size - 1) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void ensureDataFiles(void) {
    const char *files[] = {
        USERS_FILE, POSTS_FILE, LIKES_FILE, COMMENTS_FILE,
        MESSAGES_FILE, PRODUCTS_FILE, ALUMNI_FILE
    };
    size_t i;
    for (i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        FILE *fp = fopen(files[i], "a");
        if (fp) fclose(fp);
    }
}

int replaceFile(const char *tempName, const char *originalName) {
    remove(originalName);
    if (rename(tempName, originalName) != 0) {
        printf("Could not update %s. Please check file permissions.\n", originalName);
        return 0;
    }
    return 1;
}

int nextNumericID(const char *filename, int fieldIndex) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE];
    int maxID = 0;
    if (!fp) return 1;

    while (fgets(line, sizeof(line), fp)) {
        char copy[MAX_LINE];
        char *token;
        int index = 0;
        strncpy(copy, line, sizeof(copy) - 1);
        copy[sizeof(copy) - 1] = '\0';
        token = strtok(copy, "|\r\n");
        while (token) {
            if (index == fieldIndex) {
                int value = atoi(token);
                if (value > maxID) maxID = value;
                break;
            }
            index++;
            token = strtok(NULL, "|\r\n");
        }
    }
    fclose(fp);
    return maxID + 1;
}

int usernameExists(const char *username) {
    FILE *fp = fopen(USERS_FILE, "r");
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

int studentIDExists(const char *studentID) {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[MAX_LINE], id[MAX_ID], u[MAX_NAME], p[MAX_PASS], sid[MAX_ID];
    if (!fp) return 0;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%39[^|]",
                   id, u, p, sid) == 4 &&
            strcmp(sid, studentID) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int looksLikeDIUStudentID(const char *studentID) {
    int i;
    if (strlen(studentID) != 8) return 0;
    for (i = 0; studentID[i] != '\0'; i++) {
        if (!isdigit((unsigned char)studentID[i])) return 0;
    }
    return 1;
}

int authenticateUser(const char *username, const char *password) {
    FILE *fp = fopen(USERS_FILE, "r");
    char line[MAX_LINE];
    if (!fp) return 0;

    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], u[MAX_NAME], p[MAX_PASS];
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]", id, u, p) == 3) {
            if (strcmp(u, username) == 0 && strcmp(p, password) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);
    return 0;
}

int countFileLines(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE];
    int count = 0;
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) count++;
    fclose(fp);
    return count;
}

#endif /* COMMON_H */
