
#pragma once
#include "user.hpp"

class SocialNet {
private:
    unordered_map<string, unique_ptr<User>> users;
    long long now_ts = 1;

public:
    bool add_user(const string &name) {
        string key = to_lower_str(name);
        if (users.count(key)) 
            return false;
        users[key] = make_unique<User>(name);
        return true;
    }

    bool add_friend(const string &a, const string &b) {
        string lowera = to_lower_str(a), lowerb = to_lower_str(b);
        if (!users.count(lowera) || !users.count(lowerb) || lowera == lowerb) 
            return false;
        users[lowera]->friends.insert(lowerb);
        users[lowerb]->friends.insert(lowera);
        return true;
    }

    vector<string> list_friends(const string &a) {
        string lowera = to_lower_str(a);
        vector<string> res;
        if (!users.count(lowera))
             return res;

        for (auto &f : users[lowera]->friends) {
            res.push_back(users[f]->username);
        }

        sort(res.begin(), res.end(), [](string x, string y) {
            return to_lower_str(x) < to_lower_str(y);
        });

        return res;
    }

    vector<string> suggest_friends(const string &a, int N) {
        string lowera = to_lower_str(a);
        vector<string> res;
        if (!users.count(lowera) || N == 0) 
            return res;

        unordered_map<string, int> mutual;
        for (auto &f : users[lowera]->friends) {
            for (auto &ff : users[f]->friends) {
                if (ff == lowera || users[lowera]->friends.count(ff)) continue;
                mutual[ff]++;
            }
        }
        vector<pair<int, string>> cand;
        for (auto &m : mutual)
            cand.push_back({m.second, users[m.first]->username});

        sort(cand.begin(), cand.end(), [](auto &x, auto &y) {
            if (x.first != y.first) return x.first > y.first;
            return to_lower_str(x.second) < to_lower_str(y.second);
        });

        for (auto &c : cand) {
            if ((int)res.size() >= N) break;
            res.push_back(c.second);
        }

        return res;
    }

    int degrees_of_separation(const string &a, const string &b) {
        string lowera = to_lower_str(a), lowerb = to_lower_str(b);
        if (!users.count(lowera) || !users.count(lowerb)) 
            return -2;
        if (lowera == lowerb) 
            return 0;

        queue<string> q;
        unordered_map<string, int> dist;
        q.push(lowera);
        dist[lowera] = 0;

        while (!q.empty()) {
            string cur = q.front();
            q.pop();
            for (auto &n : users[cur]->friends) {
                if (!dist.count(n)) {
                    dist[n] = dist[cur] + 1;
                    if (n == lowerb) return dist[n];
                    q.push(n);
                }
            }
        }
        return -1;
    }
    bool add_post(const string &a, const string &text) {
        string lowera = to_lower_str(a);
        if (!users.count(lowera))
             return false;
        users[lowera]->add_post(Post(now_ts++, text));
        return true;
    }

    vector<Post> output_posts(const string &a, int N) {
        string lowera = to_lower_str(a);
        if (!users.count(lowera)) return {};
        return users[lowera]->get_posts(N);
    }
};
