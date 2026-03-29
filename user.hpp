
#pragma once
#include "avl.hpp"


string to_lower_str(const string &s) {
    string r = s;
    for (char &c : r) {
        if (c == '_') c = ' '; // Convert underscore to space
        c = tolower((unsigned char)c);
    }
    return r;
}
struct User {
    string username;
    string lowname; 
    unordered_set<string> friends; 
    AVLNode *posts_root;

    User(const string &name = "") {
        username = name;
        lowname = to_lower_str(name);
        posts_root = nullptr;
    }

    void add_post(const Post &p) {
        posts_root = avl_insert(posts_root, p);
    }

    vector<Post> get_posts(int N) {
        vector<Post> result;
        collect_descending(posts_root, result, N);
        return result;
    }
};