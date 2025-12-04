# Social Media Platform - In-Memory Network System

This project implements a comprehensive social media platform with friend management, post sharing, and social network analytics. The system is built using advanced data structures including AVL trees for efficient storage and retrieval of user data, posts, and friend suggestions.

---

## Data Structures Implemented

### 1\. AVL Tree for Posts (`AVL\_posts.h`)

* **Purpose:** Manages user posts in chronological order with efficient insertion and retrieval.
* **Implementation:** Each post is stored as a node containing timestamp, content, and AVL tree properties. Posts are ordered by timestamp, allowing quick access to recent posts.
* **Key Features:**

  * Self-balancing for O(log n) operations
  * Timestamp-based ordering for chronological post display
  * Efficient retrieval of most recent posts

### 2\. AVL Tree for Friend Lists (`AVL\_listfriends`)

* **Purpose:** Maintains alphabetically sorted friend lists for each user.
* **Implementation:** Uses string comparison for lexicographic ordering of friend names.
* **Key Features:**

  * O(log n) friend lookup and insertion
  * Alphabetical ordering for organized display
  * Efficient friend existence checking

### 3\. AVL Tree for Friend Suggestions (`AVL\_suggestfriends`)

* **Purpose:** Ranks potential friends based on mutual friend count and lexicographic priority.
* **Implementation:** Nodes store friend name and mutual friend count, with dual sorting criteria.
* **Key Features:**

  * Primary sorting by mutual friend count (descending)
  * Secondary sorting by name (ascending for ties)
  * Dynamic insertion, deletion, and updates for changing friend networks

### 4\. Map for User Management

* **Purpose:** Provides O(Log(n)) time user lookup by username.
* **Implementation:** Uses `std::map` for reliable user storage and retrieval.
* **Key Features:**

  * Case-insensitive username handling
  * Fast user existence checking
  * Efficient user object access

---

## System Architecture

### User Class Structure

Each user object contains:

* **Username:** Unique identifier (case-insensitive)
* **Friend Network:** AVL tree of direct friends + vector for graph traversal
* **Posts:** AVL tree of timestamped posts
* **Friend Suggestions:** AVL tree of potential friends with mutual friend counts
* **Social Graph:** Integrated network for degree of separation calculations

### Network Analysis Features

* **Mutual Friend Tracking:** Automatic calculation and maintenance of mutual friend counts
* **Friend Suggestions:** Intelligent recommendations based on network proximity
* **Degree of Separation:** BFS-based shortest path calculation between users
* **Dynamic Updates:** Real-time adjustment of suggestions when new friendships form

---

## How to Compile and Run

### Compilation

Use a C++ compiler with C++17 support:

```sh
g++ -std=c++17 -Wall -Wextra main.cpp -o main
```

Or use the provided build scripts:

**Linux/macOS/WSL:**

```bash
chmod +x run.sh
./run.sh
```

**Windows:**

```cmd
run.bat
```

### Execution

Run the program from your terminal:

```sh
./main
```

The program will display a command prompt waiting for user input.

---

## Command Reference

### User Management

* `ADD\_USER <username>`: Creates a new user with the specified username (case-insensitive).
* `LIST\_FRIENDS <username>`: Displays all friends of the specified user in alphabetical order.

### Social Network Operations

* `ADD\_FRIEND <username1> <username2>`: Establishes a bidirectional friendship between two users. **Automatically updates mutual friend suggestions for connected users.**
* `SUGGEST\_FRIENDS <username> <n>`: Shows top n friend suggestions based on mutual friend count.
* `DEGREE\_OF\_SEPARATION <username1> <username2>`: Calculates the shortest path between two users in the social network.

### Post Management

* `ADD\_POST <username> <content>`: Creates a new post with the current timestamp for the specified user.
* `OUTPUT\_POSTS <username> <n>`: Displays the n most recent posts from the user in reverse chronological order.

### Program Control

* `EXIT`: Terminates the program gracefully.

---

## Advanced Features

### Intelligent Friend Suggestions

The system implements a sophisticated friend suggestion algorithm:

1. **Mutual Friend Analysis:** Tracks common connections between users
2. **Dynamic Updates:** Adjusts suggestions when new friendships are formed
3. **Prioritized Ranking:** Orders suggestions by mutual friend count, with lexicographic tiebreaking
4. **Efficient Maintenance:** Uses AVL trees for O(log n) suggestion updates

### Social Network Analysis

* **BFS Traversal:** Implements breadth-first search for finding shortest social paths
* **Graph Representation:** Maintains both tree structures for efficiency and graph connections for traversal
* **Connection Tracking:** Real-time analysis of network connectivity

### Temporal Post Management

* **Chronological Ordering:** Posts automatically sorted by timestamp
* **Efficient Retrieval:** O(log n) access to recent posts
* **Scalable Storage:** AVL tree ensures balanced performance as post count grows

---

## Error Handling

* **Invalid Commands:** Clear error messages for unrecognized commands
* **Missing Arguments:** Validation of required parameters for each command
* **User Not Found:** Appropriate messaging when referencing non-existent users
* **Duplicate Users:** Prevention of username conflicts
* **Invalid Numeric Input:** Validation for commands requiring integer parameters
* **Friendship Conflicts:** Detection of existing friendships to prevent duplicates

---

## Performance Characteristics

* **User Lookup:** O(1) average time using hash map
* **Friend Operations:** O(n log n) for insertion, deletion, and O(log n) for lookup using AVL trees
* **Post Operations:** O(log n) for insertion and O(n) for displaying n recent posts
* **Friend Suggestions:** O(log n) per user for updates and O(n) for displaying top n suggestions
* **Degree of Separation:** O(V + E) using BFS where V is users and E is friendships

---

## Design Decisions

* **AVL Trees:** Chosen over hash tables for friend/post management to maintain sorted order
* **Dual Data Structures:** Trees for efficiency + vectors for graph algorithms
* **Case Insensitivity:** Username normalization for better user experience
* **Dynamic Suggestion Updates:** Real-time friend recommendation adjustment
* **Timestamp Integration:** Built-in time tracking for post chronology
* **Memory Management:** Proper object lifecycle with dynamic allocation

---

## Build Scripts

### Shell Script (Linux/macOS/WSL)

```bash
#!/bin/bash
echo "========================================"
echo "    Social Media Platform Builder"
echo "========================================"
g++ -std=c++17 -Wall -Wextra main.cpp -o main
if \[ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running the program..."
    ./main
else
    echo "Compilation failed!"
fi
```

### Batch Script (Windows)

```batch
@echo off
echo ========================================
echo    Social Media Platform Builder
echo ========================================
g++ -std=c++17 -Wall -Wextra main.cpp -o main.exe
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Running the program...
    main.exe
) else (
    echo Compilation failed!
)
pause
```

### Makefile

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET = main
SOURCE = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all run clean
```

---

## Example Usage

```
Enter command: 
ADD\_USER alice
User created successfully with username: alice

Enter command:
ADD\_USER bob  
User created successfully with username: bob

Enter command:
ADD\_FRIEND alice bob
Friend added successfully: alice <-> bob

Enter command:
ADD\_POST alice Hello everyone, this is my first post!
posted successfully

Enter command:
OUTPUT\_POSTS alice 5
Showing latest 1 posts 
Posted at : Tue Oct 29 14:30:25 2025
Hello everyone, this is my first post!

Enter command:
SUGGEST\_FRIENDS alice 3
no suggested friends available 

Enter command:
EXIT
```

---

## RAGHAV CHANDAK

* **Assignment:** COL106 Long Assignment 2
* **Course:** Data Structures and Algorithms
