#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include <queue>
#include <memory> 
//the class friends is the graph in adjacency list format. Unordered map of key = username
// value = set of friendly usernames. unordered was considered for faster insertion deletion etc but need fast listing too.

class Friends { 
private:
    std::unordered_map<std::string, std::set<std::string>> adj;
    
public:
    bool exist(const std::string& username);
    std::set<std::string> get_friends(const std::string& username);
    void add_u(const std::string& username);
    void add_f(const std::string& user1, const std::string& user2);
    std::vector<std::string> suggest_f(const std::string& username, int n);
    int get_dos(const std::string& user1, const std::string& user2);
};

// Posts is an AVL tree, same as the one i wrote in lab. modified for this use

struct Node {
    long long timestamp;
    std::string content;
    Node* left;
    Node* right;
    int height;
    
    Node(long long ts, const std::string& c) 
        : timestamp(ts), content(c), left(nullptr), right(nullptr), height(1) {}
};

class Posts {
private:
    Node* root;
    int counter;
    
    int getHeight(Node* node);
    int getBalance(Node* node);
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* insert(Node* node, long long timestamp, const std::string& content);
    void traversal(Node* node, std::vector<std::string>& posts, int& count, int limit);
    void destroyTree(Node* node);
    
public:
    Posts();
    ~Posts();
    
    void addPost(const std::string& content);
    std::vector<std::string> lastposts(int n);
};

class HashMap {
private:
    std::unordered_map<std::string, std::unique_ptr<Posts>> posts;

public:
    HashMap() = default;
    ~HashMap() = default;

    void add(const std::string& username);
    Posts* getposts(const std::string& username);
    bool exist(const std::string& username);
};

class InputCleaner {
public:
    static std::string toLower(const std::string& s);
    static std::string trim(const std::string& s);
    static std::string normalize(const std::string& s);
};

class SocialNet {
private:
    Friends& friendsGraph;    
    HashMap& userPostsMap;     

public:
    SocialNet(Friends& fg, HashMap& upm) : friendsGraph(fg), userPostsMap(upm) {}

    void addUser(const std::string& username);
    bool addFriend(const std::string& user1, const std::string& user2);
    bool listFriends(const std::string& username);
    bool suggestFriends(const std::string& username, int n);
    bool degreesOfSeparation(const std::string& user1, const std::string& user2);
    bool addPost(const std::string& username, const std::string& content);
    bool outputPosts(const std::string& username, int n);
    bool exist(const std::string& username);
};
