#include "header.hpp"
#include <algorithm>
#include <map>
#include <queue>
#include <unordered_map>
using namespace std;

// ==================== HELPERS ====================

bool Friends::exist(const string& username) {
    return adj.find(username) != adj.end();
}

set<string> Friends::get_friends(const string& username) {
    if (!exist(username)) return {};
    return adj.at(username);
}


// ==================== EASY STUFFS ====================

void Friends::add_u(const string& username) {
    if (!exist(username)) {
        adj[username] = set<string>();
    }
}

void Friends::add_f(const string& user1, const string& user2) {
    adj[user1].insert(user2);
    adj[user2].insert(user1);
}

// ==================== MAIN STUFFS ====================


vector<string> Friends::suggest_f(const string& username, int n) {
    if (n <= 0 || !exist(username)) return {};

    map<string, int> mutual_count;
    set<string> friends = get_friends(username);

    for (const auto& name : friends) {
        for (const auto& second_friend : adj[name]) {
            if (second_friend != username &&
                friends.find(second_friend) == friends.end()) {
                mutual_count[second_friend]++;
            }
        }
    }

    vector<pair<int, string>> candidates;
    candidates.reserve(mutual_count.size());
    for (const auto& p : mutual_count) {
        candidates.push_back({-p.second, p.first});
    }

    sort(candidates.begin(), candidates.end());

    vector<string> suggestions;
    int count = min(n, (int)candidates.size());
    suggestions.reserve(count);
    for (int i = 0; i < count; i++) {
        suggestions.push_back(candidates[i].second);
    }
    return suggestions;
}

int Friends::get_dos(const string& user1, const string& user2) {
    if (!exist(user1) || !exist(user2)) return -1;
    if (user1 == user2) return 0;

    unordered_map<string, int> distance;
    queue<string> q;

    q.push(user1);
    distance[user1] = 0;

    while (!q.empty()) {
        string current = q.front(); q.pop();
        if (current == user2) return distance[current];

        for (const auto& neighbor : adj[current]) {
            if (distance.find(neighbor) == distance.end()) {
                distance[neighbor] = distance[current] + 1;
                q.push(neighbor);
            }
        }
    }
    return -1;
}