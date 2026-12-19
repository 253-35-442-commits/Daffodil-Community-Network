#ifndef FEED_H
#define FEED_H

#include "common.h"

/* ============================================================================
   MEMBER 2: SOCIAL NEWS FEED, POSTS, LIKES, COMMENTS & DIRECT MESSAGING
   ============================================================================ */

int feed_alreadyLiked(const char *postID, const char *username) {
    FILE *fp = fopen(LIKES_FILE, "r");
    char line[MAX_LINE], pid[MAX_ID], liker[MAX_NAME];
    if (!fp) return 0;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%39[^|]|%59[^\r\n]", pid, liker) == 2 &&
            strcmp(pid, postID) == 0 && strcmp(liker, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void feed_likePost(const char *postID) {
    FILE *fp;
    if (feed_alreadyLiked(postID, loggedInUser)) {
        printf("You have already liked this post.\n");
        return;
    }
    fp = fopen(LIKES_FILE, "a");
    if (!fp) {
        printf("Could not open likes file.\n");
        return;
    }
    fprintf(fp, "%s|%s\n", postID, loggedInUser);
    fclose(fp);
    printf("You liked Post %s.\n", postID);
}

void feed_commentPost(const char *postID) {
    char comment[MAX_TEXT];
    FILE *fp;
    safeField("Write comment: ", comment, sizeof(comment));
    fp = fopen(COMMENTS_FILE, "a");
    if (!fp) {
        printf("Could not open comments file.\n");
        return;
    }
    fprintf(fp, "%s|%s|%s\n", postID, loggedInUser, comment);
    fclose(fp);
    printf("Comment added successfully.\n");
}

void feed_displaySinglePost(const Post *p, int index, int total) {
    printLine();
    printf("Post %d of %d  |  Post ID: %s\n", index + 1, total, p->id);
    printf("Posted by %s: %s\n", p->user, p->content);
    printf("Likes: ");
    {
        FILE *lf = fopen(LIKES_FILE, "r");
        char lline[MAX_LINE], pid[MAX_ID], liker[MAX_NAME];
        int likes = 0;
        if (lf) {
            while (fgets(lline, sizeof(lline), lf)) {
                if (sscanf(lline, "%39[^|]|%59[^\r\n]", pid, liker) == 2 &&
                    strcmp(pid, p->id) == 0) likes++;
            }
            fclose(lf);
        }
        printf("%d\n", likes);
    }
    printf("Comments:\n");
    {
        FILE *cf = fopen(COMMENTS_FILE, "r");
        char cline[MAX_LINE], pid[MAX_ID], commenter[MAX_NAME], comment[MAX_TEXT];
        int any = 0;
        if (cf) {
            while (fgets(cline, sizeof(cline), cf)) {
                if (sscanf(cline, "%39[^|]|%59[^|]|%1199[^\r\n]",
                           pid, commenter, comment) == 3 &&
                    strcmp(pid, p->id) == 0) {
                    printf("  %s: %s\n", commenter, comment);
                    any = 1;
                }
            }
            fclose(cf);
        }
        if (!any) printf("  No comments yet.\n");
    }
}

void feed_viewNewsFeed(void) {
    FILE *fp = fopen(POSTS_FILE, "r");
    static Post posts[MAX_POSTS];
    char line[MAX_LINE];
    int total = 0;
    int current = 0;

    printLine();
    printf("                         NEWS FEED\n");
    printLine();

    if (!fp) {
        printf("No posts available.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) && total < MAX_POSTS) {
        trimNewline(line);
        if (sscanf(line, "%39[^|]|%59[^|]|%1199[^\n]",
                   posts[total].id, posts[total].user, posts[total].content) == 3) {
            total++;
        }
    }
    fclose(fp);

    if (total == 0) {
        printf("No posts yet. Be the first to post!\n");
        return;
    }

    while (1) {
        int action;
        feed_displaySinglePost(&posts[current], current, total);
        printLine();
        printf("[1] Like   [2] Comment   [3] Next Post   [4] Previous Post   [0] Exit Feed\n");
        action = readInt("Choose an option: ");

        if (action == 1) {
            feed_likePost(posts[current].id);
        } else if (action == 2) {
            feed_commentPost(posts[current].id);
        } else if (action == 3) {
            if (current < total - 1) current++;
            else printf("You are already on the last post.\n");
        } else if (action == 4) {
            if (current > 0) current--;
            else printf("You are already on the first post.\n");
        } else if (action == 0) {
            break;
        } else {
            printf("Invalid option. Please choose 1, 2, 3, 4, or 0.\n");
        }
    }
}

void feed_createPost(void) {
    char content[MAX_TEXT];
    int postID = nextNumericID(POSTS_FILE, 0);
    FILE *fp;

    printLine();
    printf("                       CREATE POST\n");
    printLine();
    safeField("Write your post: ", content, sizeof(content));

    fp = fopen(POSTS_FILE, "a");
    if (!fp) {
        printf("Could not open posts file.\n");
        return;
    }
    fprintf(fp, "%d|%s|%s\n", postID, loggedInUser, content);
    fclose(fp);
    printf("Post published successfully. Post ID: %d\n", postID);
}

void feed_deleteOwnPost(void) {
    char postID[MAX_ID];
    FILE *in, *out;
    char line[MAX_LINE];
    int deleted = 0;

    safeField("Enter your Post ID to delete: ", postID, sizeof(postID));
    in = fopen(POSTS_FILE, "r");
    out = fopen("posts_temp.txt", "w");
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Could not open post files.\n");
        return;
    }

    while (fgets(line, sizeof(line), in)) {
        char id[MAX_ID], user[MAX_NAME], content[MAX_TEXT];
        if (sscanf(line, "%39[^|]|%59[^|]|%1199[^\r\n]", id, user, content) == 3 &&
            strcmp(id, postID) == 0 && strcmp(user, loggedInUser) == 0) {
            deleted = 1;
        } else {
            fputs(line, out);
        }
    }
    fclose(in);
    fclose(out);

    if (!deleted) {
        remove("posts_temp.txt");
        printf("Post not found or you do not own this post.\n");
        return;
    }
    if (!replaceFile("posts_temp.txt", POSTS_FILE)) return;

    {
        const char *files[] = {LIKES_FILE, COMMENTS_FILE};
        const char *temps[] = {"likes_temp.txt", "comments_temp.txt"};
        int k;
        for (k = 0; k < 2; k++) {
            FILE *src = fopen(files[k], "r");
            FILE *dst = fopen(temps[k], "w");
            if (src && dst) {
                while (fgets(line, sizeof(line), src)) {
                    char pid[MAX_ID];
                    if (sscanf(line, "%39[^|]", pid) == 1 &&
                        strcmp(pid, postID) != 0) fputs(line, dst);
                }
            }
            if (src) fclose(src);
            if (dst) fclose(dst);
            if (src && dst) replaceFile(temps[k], files[k]);
        }
    }
    printf("Post deleted successfully.\n");
}

void feed_newsFeedMenu(void) {
    int choice;
    do {
        printLine();
        printf("                   NEWS FEED & POSTS\n");
        printLine();
        printf("1. View News Feed (Like & Comment)\n");
        printf("2. Create Post\n");
        printf("3. Delete My Post\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: feed_viewNewsFeed(); break;
            case 2: feed_createPost(); break;
            case 3: feed_deleteOwnPost(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void feed_sendMessageTo(const char *receiver) {
    char message[MAX_TEXT];
    FILE *fp;

    if (!usernameExists(receiver)) {
        printf("This user does not exist.\n");
        return;
    }
    if (strcmp(receiver, loggedInUser) == 0) {
        printf("You cannot send a message to yourself.\n");
        return;
    }
    safeField("Message: ", message, sizeof(message));

    fp = fopen(MESSAGES_FILE, "a");
    if (!fp) {
        printf("Could not open messages file.\n");
        return;
    }
    fprintf(fp, "%s|%s|%s\n", loggedInUser, receiver, message);
    fclose(fp);
    printf("Message sent successfully to %s.\n", receiver);
}

void feed_sendMessage(void) {
    char receiver[MAX_NAME];
    safeField("Receiver username: ", receiver, sizeof(receiver));
    feed_sendMessageTo(receiver);
}

void feed_viewInbox(void) {
    FILE *fp = fopen(MESSAGES_FILE, "r");
    char line[MAX_LINE];
    int count = 0;

    printLine();
    printf("                           INBOX\n");
    printLine();

    if (!fp) {
        printf("No messages found.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp)) {
        char sender[MAX_NAME], receiver[MAX_NAME], message[MAX_TEXT];
        if (sscanf(line, "%59[^|]|%59[^|]|%1199[^\r\n]",
                   sender, receiver, message) == 3 &&
            strcmp(receiver, loggedInUser) == 0) {
            printf("From: %s\nMessage: %s\n", sender, message);
            printLine();
            count++;
        }
    }
    fclose(fp);
    if (!count) printf("Your inbox is empty.\n");
}

void feed_viewConversation(void) {
    char other[MAX_NAME];
    FILE *fp;
    char line[MAX_LINE];
    int count = 0;

    safeField("Enter username to view conversation: ", other, sizeof(other));
    if (!usernameExists(other)) {
        printf("User not found.\n");
        return;
    }

    fp = fopen(MESSAGES_FILE, "r");
    if (!fp) {
        printf("No messages found.\n");
        return;
    }

    printLine();
    printf("Conversation with %s\n", other);
    printLine();

    while (fgets(line, sizeof(line), fp)) {
        char sender[MAX_NAME], receiver[MAX_NAME], message[MAX_TEXT];
        if (sscanf(line, "%59[^|]|%59[^|]|%1199[^\r\n]",
                   sender, receiver, message) == 3) {
            if ((strcmp(sender, loggedInUser) == 0 && strcmp(receiver, other) == 0) ||
                (strcmp(sender, other) == 0 && strcmp(receiver, loggedInUser) == 0)) {
                printf("%s: %s\n", sender, message);
                count++;
            }
        }
    }
    fclose(fp);
    if (!count) printf("No conversation yet.\n");
}

void feed_messagesMenu(void) {
    int choice;
    do {
        printLine();
        printf("                      MESSAGES MENU\n");
        printLine();
        printf("1. Send Message\n");
        printf("2. View Inbox\n");
        printf("3. View Conversation\n");
        printf("0. Back to Dashboard\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: feed_sendMessage(); break;
            case 2: feed_viewInbox(); break;
            case 3: feed_viewConversation(); break;
            case 0: break;
            default: printf("Invalid choice. Please try again.\n");
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

/* Standalone runner for feed.c */
void feed_run(void) {
    char username[MAX_NAME], password[MAX_PASS];
    int choice;

    printLine();
    printf("            FEED & MESSAGES (STANDALONE TEST)\n");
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
        printf("          FEED & MESSAGES (@%s)\n", loggedInUser);
        printLine();
        printf("1. News Feed & Posts\n");
        printf("2. Messages\n");
        printf("0. Logout\n");

        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: feed_newsFeedMenu(); break;
            case 2: feed_messagesMenu(); break;
            case 0: loggedInUser[0] = '\0'; break;
            default: printf("Invalid choice.\n"); pauseScreen();
        }
    } while (choice != 0);
}

#endif /* FEED_H */
