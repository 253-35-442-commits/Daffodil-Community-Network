/* ============================================================================
   DAFFODIL COMMUNITY NETWORK (DCN) - Master Entry Point
   Clean modular structure (common.h + student.h + feed.h + alumni.h + campus.h)
   with the classic Student Registration / Login -> 8-Option User Dashboard flow.
   ============================================================================ */

#include "student.h"
#include "feed.h"
#include "alumni.h"
#include "campus.h"

void userDashboard(void) {
    int choice;
    do {
        printLine();
        printf("             DAFFODIL COMMUNITY NETWORK\n");
        printf("                    Welcome, %s\n", loggedInUser);
        printLine();
        printf("1. Profile\n");
        printf("2. News Feed & Posts\n");
        printf("3. Messages\n");
        printf("4. Marketplace\n");
        printf("5. Search User\n");
        printf("6. DIU Campus AI Assistant\n");
        printf("7. Alumni Connect & Mentorship\n");
        printf("8. Department Groups & Search\n");
        printf("0. Logout\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: student_profileMenu(); break;
            case 2: feed_newsFeedMenu(); break;
            case 3: feed_messagesMenu(); break;
            case 4: campus_marketplaceMenu(); break;
            case 5:
                student_searchUser();
                pauseScreen();
                break;
            case 6:
                campus_aiChatbot();
                break;
            case 7:
                alumni_menu();
                break;
            case 8:
                student_departmentMenu();
                break;
            case 0:
                loggedInUser[0] = '\0';
                printf("Logged out successfully.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                pauseScreen();
        }
    } while (choice != 0);
}

void loginUser(void) {
    char username[MAX_NAME], password[MAX_PASS];
    printLine();
    printf("                      STUDENT LOGIN\n");
    printLine();

    safeField("Username: ", username, sizeof(username));
    safeField("Password: ", password, sizeof(password));

    if (authenticateUser(username, password)) {
        strcpy(loggedInUser, username);
        printf("\nLogin successful. Welcome, %s!\n", loggedInUser);
        userDashboard();
    } else {
        printf("\nIncorrect username or password.\n");
    }
}

int main(void) {
    int choice;
    ensureDataFiles();

    printLine();
    printf("          DAFFODIL COMMUNITY NETWORK (DCN)\n");
    printf("          Student Social & Communication System\n");
    printLine();

    do {
        printf("\nMAIN MENU\n");
        printf("1. Student Registration\n");
        printf("2. Student Login\n");
        printf("0. Exit\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1:
                student_register();
                pauseScreen();
                break;
            case 2:
                loginUser();
                break;
            case 0:
                printf("Thank you for using DCN. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
