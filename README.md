# SocialNet Simulator

A command-line social network simulator implementing a graph-based friendship network and AVL tree for post management with comprehensive error handling and user-friendly interface.

## Compilation

Make the compile script executable and run it:

```bash
chmod +x compile.sh
./compile.sh
```

Or compile manually:

```bash
g++ -std=c++11 -Wall -Iinclude -o socialnet src/main.cpp src/SocialNet.cpp src/Friends.cpp src/Posts.cpp src/HashMap.cpp
```

## Running the Program

```bash
./socialnet
```

Once running, type `HELP` to see all available commands.


## Commands

Commands are **case-insensitive** and can use either **underscores** or **spaces** between words.

Type `HELP` anytime to see the full command list

### User Management
- `ADD_USER <username>`
  - Add a new user to the network
  - Example: `ADD_USER Alice`
  - **Errors checked**: Duplicate users, empty username

### Friendship Operations
- `ADD_FRIEND <username1> <username2>`
  - Create bidirectional friendship
  - Example: `ADD_FRIEND Alice Bob`
  - **Errors checked**: Non-existent users, self-friending, empty names

- `LIST_FRIENDS <username>`
  - List friends alphabetically
  - Example: `LIST_FRIENDS Alice`
  - **Errors checked**: Non-existent user

- `SUGGEST_FRIENDS <username> <N>`
  - Suggest N friends based on mutual connections
  - Example: `SUGGEST_FRIENDS Alice 5`
  - **Errors checked**: Non-existent user, negative N

- `DEGREES_OF_SEPARATION <username1> <username2>`
  - Find shortest path length between users
  - Example: `DEGREES_OF_SEPARATION Alice Bob`
  - **Errors checked**: Non-existent users

### Post Operations
- `ADD_POST <username> "<post content>"`
  - Add a post (content must be in quotes)
  - Example: `ADD_POST Alice "Hello World!"`
  - **Errors checked**: Non-existent user, missing quotes, empty content

- `OUTPUT_POSTS <username> <N>`
  - Show N most recent posts (-1 for all posts)
  - Example: `OUTPUT_POSTS Alice -1`
  - **Errors checked**: Non-existent user

### Utility Commands
- `HELP` - Show all available commands
- `EXIT` or `QUIT` - Exit the program

## Example Usage with Error Handling

```bash
./socialnet
```

```



# Social Network Project — Class Overview

### Friends
Manages the social graph using an adjacency list.  
Stores friendships between users and provides friend suggestions, listing, and degree-of-separation queries.

### Posts
Stores user posts in an AVL tree for efficient insertion and retrieval of recent posts.

### HashMap
Maps each username to their corresponding `Posts` object.  
Handles creation and retrieval of per-user post data.

### InputCleaner
Provides static utility functions to trim, lowercase, and normalize user input.

### SocialNet
Main controller class that connects all components.  
Handles user creation, friendships, friend suggestions, post creation, and post listing.



## Error Handling & Validation

The simulator includes comprehensive error checking:

✓ **User validation**: Checks if users exist before operations  
✓ **Duplicate prevention**: Won't add the same user twice  
✓ **Self-friending prevention**: Users can't befriend themselves  
✓ **Parameter validation**: Ensures all required parameters are provided  
✓ **Format validation**: Checks for proper quote usage in posts  
✓ **Helpful error messages**: Clear guidance when something goes wrong  
✓ **Command suggestions**: Type HELP to see all available commands  

## Technical Features

- **Case-insensitive**: Commands and usernames work in any case
- **Flexible syntax**: Use underscores (ADD_USER) or spaces (ADD USER)
- **Whitespace handling**: Multiple spaces are normalized automatically
- **Efficient data structures**: 
  - Adjacency list for O(V+E) graph operations
  - AVL tree for O(log N) post insertion and retrieval
  - HashMap for O(1) user lookup
- **Memory safe**: Proper destructors and copy prevention
- **Modular design**: Each component can be replaced independently

## Implementation Details

- **Graph**: Adjacency list using `unordered_map<string, set<string>>`
- **AVL Tree**: Self-balancing BST with insert-only operations (no delete)
- **BFS**: Used for shortest path calculation
- **Friend Suggestions**: Ranked by mutual friend count, ties broken alphabetically
- **Memory Safety**: Proper destructors and copy prevention to avoid memory leaks
