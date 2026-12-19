#ifndef CAMPUS_H
#define CAMPUS_H

#include "common.h"

/* ============================================================================
   MEMBER 3 (PART B): STUDENT MARKETPLACE & DIU CAMPUS AI ASSISTANT
   ============================================================================ */

void campus_addProduct(void) {
    char name[MAX_NAME], description[MAX_TEXT], priceText[40];
    double price;
    char *end;
    int productID;
    FILE *fp;

    safeField("Product name: ", name, sizeof(name));
    safeField("Short description: ", description, sizeof(description));
    safeField("Price (BDT): ", priceText, sizeof(priceText));
    price = strtod(priceText, &end);
    if (price <= 0 || *end != '\0') {
        printf("Please enter a valid positive price.\n");
        return;
    }

    productID = nextNumericID(PRODUCTS_FILE, 0);
    fp = fopen(PRODUCTS_FILE, "a");
    if (!fp) {
        printf("Could not open products file.\n");
        return;
    }
    fprintf(fp, "%d|%s|%s|%.2f|Available|%s\n",
            productID, loggedInUser, name, price, description);
    fclose(fp);
    printf("Product listed successfully. Product ID: %d\n", productID);
}

void campus_viewMarketplace(void) {
    FILE *fp = fopen(PRODUCTS_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    printLine();
    printf("                       MARKETPLACE\n");
    printLine();

    if (!fp) {
        printf("No products available.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], seller[MAX_NAME], name[MAX_NAME];
        char status[MAX_NAME], description[MAX_TEXT];
        double price;
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%lf|%59[^|]|%1199[^\r\n]",
                   id, seller, name, &price, status, description) == 6) {
            printf("Product ID : %s\n", id);
            printf("Product    : %s\n", name);
            printf("Seller     : %s\n", seller);
            printf("Price      : BDT %.2f\n", price);
            printf("Status     : %s\n", status);
            printf("Details    : %s\n", description);
            printLine();
            count++;
        }
    }
    fclose(fp);
    if (!count) printf("No products listed yet.\n");
}

void campus_searchProduct(void) {
    char key[MAX_NAME];
    FILE *fp = fopen(PRODUCTS_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    safeField("Enter product keyword: ", key, sizeof(key));
    if (!fp) {
        printf("Could not open products file.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp)) {
        char id[MAX_ID], seller[MAX_NAME], name[MAX_NAME];
        char status[MAX_NAME], description[MAX_TEXT];
        double price;
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%lf|%59[^|]|%1199[^\r\n]",
                   id, seller, name, &price, status, description) == 6 &&
            (strstr(name, key) != NULL || strstr(description, key) != NULL)) {
            printf("ID: %s | %s | Seller: %s | BDT %.2f | %s\n",
                   id, name, seller, price, status);
            count++;
        }
    }
    fclose(fp);
    if (!count) printf("No matching product found.\n");
}

void campus_buyProduct(void) {
    char productID[MAX_ID];
    FILE *in, *out;
    char line[MAX_LINE];
    int found = 0, ownProduct = 0;

    safeField("Enter Product ID you want to buy: ", productID, sizeof(productID));
    in = fopen(PRODUCTS_FILE, "r");
    out = fopen("products_temp.txt", "w");
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Could not open product files.\n");
        return;
    }

    while (fgets(line, sizeof(line), in)) {
        char id[MAX_ID], seller[MAX_NAME], name[MAX_NAME];
        char status[MAX_NAME], description[MAX_TEXT];
        double price;
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%lf|%59[^|]|%1199[^\r\n]",
                   id, seller, name, &price, status, description) == 6 &&
            strcmp(id, productID) == 0) {
            found = 1;
            if (strcmp(seller, loggedInUser) == 0) {
                ownProduct = 1;
                fputs(line, out);
            } else if (strcmp(status, "Available") == 0) {
                fprintf(out, "%s|%s|%s|%.2f|Sold|%s\n",
                        id, seller, name, price, description);
            } else {
                fputs(line, out);
            }
        } else {
            fputs(line, out);
        }
    }
    fclose(in);
    fclose(out);

    if (!found) {
        remove("products_temp.txt");
        printf("Product not found.\n");
    } else if (ownProduct) {
        remove("products_temp.txt");
        printf("You cannot buy your own product.\n");
    } else if (replaceFile("products_temp.txt", PRODUCTS_FILE)) {
        printf("If the product was available, its status is now Sold.\n");
        printf("Contact the seller through the messaging system to complete the deal.\n");
    }
}

void campus_deleteOwnProduct(void) {
    char productID[MAX_ID];
    FILE *in, *out;
    char line[MAX_LINE];
    int deleted = 0;

    safeField("Enter Product ID to remove: ", productID, sizeof(productID));
    in = fopen(PRODUCTS_FILE, "r");
    out = fopen("products_temp.txt", "w");
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Could not open product files.\n");
        return;
    }
    while (fgets(line, sizeof(line), in)) {
        char id[MAX_ID], seller[MAX_NAME], name[MAX_NAME];
        char status[MAX_NAME], description[MAX_TEXT];
        double price;
        if (sscanf(line, "%39[^|]|%59[^|]|%59[^|]|%lf|%59[^|]|%1199[^\r\n]",
                   id, seller, name, &price, status, description) == 6 &&
            strcmp(id, productID) == 0 && strcmp(seller, loggedInUser) == 0) {
            deleted = 1;
        } else {
            fputs(line, out);
        }
    }
    fclose(in);
    fclose(out);

    if (!deleted) {
        remove("products_temp.txt");
        printf("Product not found or you are not the seller.\n");
    } else if (replaceFile("products_temp.txt", PRODUCTS_FILE)) {
        printf("Your product listing was removed.\n");
    }
}

void campus_marketplaceMenu(void) {
    int choice;
    do {
        printLine();
        printf("                     MARKETPLACE MENU\n");
        printLine();
        printf("1. View Marketplace\n");
        printf("2. Add Product to Marketplace\n");
        printf("3. Search Product\n");
        printf("4. Buy Product (mark as Sold)\n");
        printf("5. Remove My Product Listing\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: campus_viewMarketplace(); break;
            case 2: campus_addProduct(); break;
            case 3: campus_searchProduct(); break;
            case 4: campus_buyProduct(); break;
            case 5: campus_deleteOwnProduct(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void campus_aiChatbot(void) {
    int choice;
    do {
        printLine();
        printf("              DIU CAMPUS AI ASSISTANT (DCN-AI)\n");
        printLine();
        printf("AI: Hello %s! Select a topic below:\n\n", loggedInUser);
        printf("1. DIU Campus Location\n");
        printf("2. Student Bus & Transport Info\n");
        printf("3. Student Portal & BLC Help\n");
        printf("4. DIU Grading & CGPA Scale\n");
        printf("5. How to Use DCN Features\n");
        printf("6. Live DCN Community Stats\n");
        printf("7. About DCN-AI Assistant\n");
        printf("0. Back to Dashboard\n");
        printLine();

        choice = readInt("Choose an option: ");
        printf("\n");

        switch (choice) {
            case 1:
                printf("AI: Daffodil International University (DIU) main campus is located at\n");
                printf("    Daffodil Smart City, Birulia, Savar, Dhaka-1216.\n");
                break;
            case 2:
                printf("AI: DIU operates student transport buses across major Dhaka routes\n");
                printf("    (Dhanmondi, Mirpur, Uttara, Savar, Tongi, Narayanganj, etc.).\n");
                printf("    Always carry your DIU Student ID card when boarding.\n");
                break;
            case 3:
                printf("AI: Use the DIU Student Portal (studentportal.diu.edu.bd) for registration,\n");
                printf("    results, and payment clearance. Use BLC (elearn.daffodilvarsity.edu.bd)\n");
                printf("    for course materials, quizzes, and assignment submissions.\n");
                break;
            case 4:
                printf("AI: DIU follows a 4.00 grading scale:\n");
                printf("    80%%+ = A+ (4.00), 75-79%% = A (3.75), 70-74%% = A- (3.50),\n");
                printf("    65-69%% = B+ (3.25), 60-64%% = B (3.00). Minimum pass mark is 40%% (D).\n");
                break;
            case 5:
                printf("AI: Quick Guide to DCN Features:\n");
                printf("    - [1. Profile]          : View or edit your Full Name and Department.\n");
                printf("    - [2. News Feed & Posts]: Browse posts (Like, Comment, Next/Previous), post, or delete.\n");
                printf("    - [3. Messages]         : Send direct messages, check Inbox, or view Conversations.\n");
                printf("    - [4. Marketplace]      : List items, search products, or buy (marks item as Sold).\n");
                printf("    - [7. Alumni Connect]   : Find DIU graduates by company/role and send messages.\n");
                printf("    - [8. Department Groups]: View students grouped by SWE, CSE, EEE, NFE, TE, ENG, THM, etc.\n");
                break;
            case 6:
                printf("AI: Live DCN Community Stats:\n");
                printf("    - Registered Students : %d\n", countFileLines(USERS_FILE));
                printf("    - Alumni Mentors      : %d\n", countFileLines(ALUMNI_FILE));
                printf("    - Total Posts         : %d\n", countFileLines(POSTS_FILE));
                printf("    - Marketplace Items   : %d\n", countFileLines(PRODUCTS_FILE));
                printf("    - Messages Exchanged  : %d\n", countFileLines(MESSAGES_FILE));
                break;
            case 7:
                printf("AI: I am DCN-AI, an offline assistant built in C for Daffodil Community Network.\n");
                break;
            case 0:
                printf("AI: Goodbye, %s! Feel free to come back anytime.\n", loggedInUser);
                break;
            default:
                printf("AI: Invalid option. Please choose a number from 0 to 7.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

/* Standalone runner for campus.c */
void campus_run(void) {
    char username[MAX_NAME], password[MAX_PASS];
    int choice;

    printLine();
    printf("          CAMPUS MODULE (STANDALONE TEST)\n");
    printLine();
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
        printf("          MARKETPLACE & AI (@%s)\n", loggedInUser);
        printLine();
        printf("1. Marketplace\n");
        printf("2. DIU Campus AI Assistant\n");
        printf("0. Logout\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: campus_marketplaceMenu(); break;
            case 2: campus_aiChatbot(); break;
            case 0: loggedInUser[0] = '\0'; break;
            default: printf("Invalid choice.\n"); pauseScreen();
        }
    } while (choice != 0);
}

#endif /* CAMPUS_H */
