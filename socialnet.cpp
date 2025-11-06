#include "header.hpp"
#include <iostream>
#include <vector>
#include <string>

using std::string;

void SocialNet::addUser(const string& username) {
    string u = InputCleaner::normalize(username);
    if (u.empty()) {
        std::cerr << "Error: Username cannot be empty\n";
        return;
    }
    if (friendsGraph.exist(u)) {
        std::cerr << "Error: User '" << u << "' already made\n";
        return;
    }
    friendsGraph.add_u(u);
    userPostsMap.add(u);
}

bool SocialNet::addFriend(const string& user1, const string& user2) {
    string u1 = InputCleaner::normalize(user1);
    string u2 = InputCleaner::normalize(user2);

    if (u1.empty() || u2.empty()) {
        std::cerr << "Error: Usernames cannot be empty\n";
        return false;
    }
    if (!friendsGraph.exist(u1)) {
        std::cerr << "Error: User '" << u1 << "' does not exist\n";
        return false;
    }
    if (!friendsGraph.exist(u2)) {
        std::cerr << "Error: User '" << u2 << "' does not exist\n";
        return false;
    }
    if (u1 == u2) {
        std::cerr << "Error: Users cannot befriend themselves\n";
        return false;
    }
    friendsGraph.add_f(u1, u2);
    return true;
}

bool SocialNet::listFriends(const string& username) {
    string u = InputCleaner::normalize(username);
    if (!friendsGraph.exist(u)) {
        std::cerr << "Error: User '" << u << "' does not exist\n";
        return false;
    }
    std::set<string> friends = friendsGraph.get_friends(u);
    for (const auto& name : friends) std::cout << name << '\n';
    return true;
}

bool SocialNet::suggestFriends(const string& username, int n) {
    string u = InputCleaner::normalize(username);
    if (!friendsGraph.exist(u)) {
        std::cerr << "Error: User '" << u << "' does not exist\n";
        return false;
    }
    if (n < 0) {
        std::cerr << "Error: Number of suggestions must be non-negative\n";
        return false;
    }
    std::vector<string> s = friendsGraph.suggest_f(u, n);
    for (const auto& v : s) std::cout << v << '\n';
    return true;
}

bool SocialNet::degreesOfSeparation(const string& user1, const string& user2) {
    string u1 = InputCleaner::normalize(user1);
    string u2 = InputCleaner::normalize(user2);

    if (!friendsGraph.exist(u1)) {
        std::cerr << "Error: User '" << u1 << "' does not exist\n";
        return false;
    }
    if (!friendsGraph.exist(u2)) {
        std::cerr << "Error: User '" << u2 << "' does not exist\n";
        return false;
    }
    int d = friendsGraph.get_dos(u1, u2);
    std::cout << d << '\n';
    return true;
}

bool SocialNet::addPost(const string& username, const string& content) {
    string u = InputCleaner::normalize(username);
    string c = InputCleaner::toLower(content);

    if (!userPostsMap.exist(u)) {
        std::cerr << "Error: User '" << u << "' does not exist\n";
        return false;
    }
    if (c.empty()) {
        std::cerr << "Error: Post content cannot be empty\n";
        return false;
    }
    if (Posts* p = userPostsMap.getposts(u)) {
        p->addPost(c);
    }
    return true;
}

bool SocialNet::outputPosts(const string& username, int n) {
    string u = InputCleaner::normalize(username);
    if (!userPostsMap.exist(u)) {
        std::cerr << "Error: User '" << u << "' does not exist\n";
        return false;
    }
    if (Posts* p = userPostsMap.getposts(u)) {
        std::vector<string> posts = p->lastposts(n);
        for (const auto& s : posts) std::cout << s << '\n';
    }
    return true;
}

bool SocialNet::exist(const string& username) {
    return friendsGraph.exist(InputCleaner::normalize(username));
}