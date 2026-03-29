
#include "socialnet.hpp"

string trim(const string &s) {
    size_t i = 0, j = s.size();
    while (i < j && isspace((unsigned char)s[i])) i++;
    while (j > i && isspace((unsigned char)s[j - 1])) j--;
    return s.substr(i, j - i);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    SocialNet sn;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;

        vector<string> words;
        for (size_t i = 0; i < line.size();) {
            if (isspace((unsigned char)line[i])) { i++; continue; }
            if (line[i] == '"') {
                size_t j = i + 1; string s;
                while (j < line.size() && line[j] != '"') s.push_back(line[j++]);
                words.push_back(s);
                i = (j < line.size() ? j + 1 : j);
            } else {
                size_t j = i; string s;
                while (j < line.size() && !isspace((unsigned char)line[j])) s.push_back(line[j++]);
                words.push_back(s);
                i = j;
            }
        }
        if (words.empty()) continue;
        auto low = [](string s) {
        for (char &c : s) {
            if (c == '_') c = ' ';  // convert underscores to spaces
            c = tolower(c);
        }
        return s;
        };

        vector<string> tl; for(auto &t:words) tl.push_back(low(t));

        if (tl[0]=="add" && tl.size()>=3 && tl[1]=="user"){
            if(sn.add_user(words[2]))
                cout<<"ADDED USER "<<words[2]<<" in the network"<<endl;
            else
                cout<<"user already exists"<<endl;
            cout<<endl;
        }
            





        else if (tl[0]=="add" && tl[1]=="friend" && tl.size()>=4){
            if(sn.add_friend(words[2], words[3])){
                cout<<"ADDED THEM AS FRIENDS"<<endl;
                cout<<endl;
            }
            else
            {
                cout<<"user does not exist"<<endl;
                cout<<endl;
            }

        }

        else if (tl[0]=="list" && tl[1]=="friends" && tl.size()>=3) {
            auto out = sn.list_friends(words[2]);
            for (auto &x : out) cout << x << endl; 
            cout << endl; 
        }
        else if (tl[0]=="suggest" && tl[1]=="friends" && tl.size()>=4) {
            int N = stoi(words[3]);
            auto out = sn.suggest_friends(words[2], N);
            for (auto &x : out) cout << x << endl; 
            cout << endl; 
        }

        else if (tl[0]=="degrees" && tl[1]=="of" && tl.size()>=5)
            if(sn.degrees_of_separation(words[3],words[4])==-2){
                cout<<"User does not exist"<<endl;
                cout<<endl;
            }
            else
                cout << sn.degrees_of_separation(words[3], words[4]) << endl; 


        else if (tl[0]=="add" && tl[1]=="post" && tl.size()>=4){
            sn.add_post(words[2], words[3]);
            cout<<"ADDED A NEW POST BY "<<words[2]<<endl;
            cout<<endl;
        }
        else if (tl[0]=="output" && tl[1]=="posts" && tl.size()>=4) {
            int N = stoi(words[3]);

            auto out = sn.output_posts(words[2], N);
            for (auto &p : out) cout << p.content << endl; 
            cout << endl; 
        }
        else{
            cout<<"NOT A RECOGNISED COMMAND, REFER TO README"<<endl;
            cout<<endl;
        }
    }
    return 0;
}