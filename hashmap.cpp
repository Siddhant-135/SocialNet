#include "header.hpp"
using namespace std;

// ==================== HELPERS ====================

bool HashMap::exist(const std::string& username) {
    return posts.find(username) != posts.end();
}

// ==================== MAIN STUFF ====================

void HashMap::add(const std::string& username) {
    if (exist(username)) {
        posts[username] = std::make_unique<Posts>();
    }
}

Posts* HashMap::getposts(const std::string& username) {
    auto it = posts.find(username);
    if (it != posts.end()) {
        return it->second.get();  
    }
    return nullptr;
}

