#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <string>
#include "header.hpp"
using namespace std;

// --- tiny helpers ---
static string lower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c){ return (char)tolower(c); });
    return s;
}
static string trim(string s) {
    size_t i = 0, j = s.size();
    while (i < j && isspace((unsigned char)s[i])) ++i;
    while (j > i && isspace((unsigned char)s[j-1])) --j;
    return s.substr(i, j-i);
}
static string between_quotes(const string& s) {
    size_t a = s.find('"');
    if (a == string::npos) return "";
    size_t b = s.find('"', a+1);
    if (b == string::npos) return "";
    return s.substr(a+1, b-a-1);
}

static void help() {
    cout << "Commands:\n"
         << "  ADD_USER <u>\n"
         << "  ADD_FRIEND <u1> <u2>\n"
         << "  LIST_FRIENDS <u>\n"
         << "  SUGGEST_FRIENDS <u> <N>\n"
         << "  DEGREES_OF_SEPARATION <u1> <u2>\n"
         << "  ADD_POST <u> \"content\"\n"
         << "  OUTPUT_POSTS <u> <N>\n"
         << "  HELP\n"
         << "  EXIT\n";
}

// returns true if handled
static bool handleCommand(const string& line, SocialNet& sn, bool& quit) {
    istringstream iss(line);
    string cmd;
    iss >> cmd;
    string cmdLower = lower(cmd);

    if (cmdLower == "help" || cmdLower == "?") { help(); return true; }
    if (cmdLower == "exit" || cmdLower == "quit") { quit = true; return true; }

    // --- ADD commands ---
    if (cmdLower == "add" || cmdLower == "add_user" || cmdLower == "addfriend" || 
        cmdLower == "add_friend" || cmdLower == "addpost" || cmdLower == "add_post") {
        
        string sub;
        if (cmdLower == "add") iss >> sub; // read "user", "friend", "post"
        else sub = cmdLower.substr(4);     // remove "add_"

        sub = lower(trim(sub));

        if (sub == "user") {
            string u; getline(iss >> ws, u); u = trim(u);
            if (u.empty()) { cerr << "Usage: ADD_USER <username>\n"; return false; }
            sn.addUser(u);
            return true;
        }
        if (sub == "friend") {
            string u1, u2; iss >> u1 >> u2;
            if (u1.empty() || u2.empty()) { cerr << "Usage: ADD_FRIEND <user1> <user2>\n"; return false; }
            return sn.addFriend(u1, u2);
        }
        if (sub == "post") {
            string u; iss >> u;
            string content = between_quotes(line);
            if (u.empty() || content.empty()) { cerr << "Usage: ADD_POST <user> \"content\"\n"; return false; }
            return sn.addPost(u, content);
        }

        cerr << "Unknown add command.\n";
        return false;
    }

    // --- LIST FRIENDS ---
    if (cmdLower == "list" || cmdLower == "list_friends") {
        string u;
        if (cmdLower == "list") iss >> u; else getline(iss >> ws, u);
        u = trim(u);
        if (u.empty()) { cerr << "Usage: LIST_FRIENDS <user>\n"; return false; }
        return sn.listFriends(u);
    }

    // --- SUGGEST FRIENDS ---
    if (cmdLower == "suggest" || cmdLower == "suggest_friends") {
        string u; int n;
        iss >> u >> n;
        if (u.empty() || iss.fail()) { cerr << "Usage: SUGGEST_FRIENDS <user> <N>\n"; return false; }
        return sn.suggestFriends(u, n);
    }

    // --- DEGREES OF SEPARATION ---
    if (cmdLower == "degrees" || cmdLower == "degrees_of_separation") {
        string u1, u2;
        iss >> u1 >> u2;
        if (u1.empty() || u2.empty()) { cerr << "Usage: DEGREES_OF_SEPARATION <u1> <u2>\n"; return false; }
        return sn.degreesOfSeparation(u1, u2);
    }

    // --- OUTPUT POSTS ---
    if (cmdLower == "output" || cmdLower == "output_posts") {
        string u; int n;
        iss >> u >> n;
        if (u.empty() || iss.fail()) { cerr << "Usage: OUTPUT_POSTS <user> <N>\n"; return false; }
        return sn.outputPosts(u, n);
    }

    cerr << "Unknown command: " << trim(line) << "\n";
    return false;
}

int main() {
    Friends f;
    HashMap h;
    SocialNet sn(f, h);

    string line;
    bool quit = false;

    while (!quit && getline(cin, line)) {
        line = trim(line);
        if (line.empty()) continue;
        handleCommand(line, sn, quit);
    }
    return 0;
}