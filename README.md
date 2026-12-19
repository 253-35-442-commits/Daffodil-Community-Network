# Daffodil Community Network (DCN)

A modular, console-based C application developed for the **SE 133: Software Development Capstone Project** at Daffodil International University (DIU). It serves as a campus social network, marketplace, alumni directory, and offline assistant powered by flat-file persistence.

## Features

- **Student Accounts & Profiles (`student.c` / `student.h`)**: User registration, authentication, profile viewing/editing, and department grouping.
- **News Feed & Direct Messaging (`feed.c` / `feed.h`)**: Create and delete posts, like/comment on posts, browse the feed, send direct messages, and view inboxes/conversations.
- **DIU Alumni Connect & Mentorship (`alumni.c` / `alumni.h`)**: Register as an alumni mentor, browse the directory, search by department/company/role, and send mentorship requests.
- **Student Marketplace & AI Assistant (`campus.c` / `campus.h`)**: List, search, buy, and remove marketplace items, plus an offline DIU Campus AI Assistant (DCN-AI) covering transport, portal/BLC help, grading scale, and live community stats.

## Project Structure

- **Source Files (`.c`)**: `main.c`, `student.c`, `feed.c`, `alumni.c`, `campus.c`
- **Header Files (`.h`)**: `common.h`, `student.h`, `feed.h`, `alumni.h`, `campus.h`
- **Data Files (`.txt`)**: `users.txt`, `posts.txt`, `likes.txt`, `comments.txt`, `messages.txt`, `products.txt`, `alumni.txt`

## How to Compile & Run

1. Make sure all `.c`, `.h`, and `.txt` files are in the same folder.
2. Open the folder in **Code::Blocks** or **VS Code**, or run GCC from the terminal:
   ```bash
   gcc main.c -o dcn
   ./dcn
