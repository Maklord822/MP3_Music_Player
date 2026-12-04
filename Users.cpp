#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

extern vector<string> users {"admin"};
extern string user = "";

bool registerUser(string name) {

   auto it = find(users.begin(), users.end(), name);

 if (it != users.end()) {
       return false;
    } else {
        users.push_back(name);
        user = name;
       return true;
    }

}

bool login(string name) {

  auto it = find(users.begin(), users.end(), name);

 if (it != users.end()) {
    user = name;
       return true;
    } else {
       return false;
    }


}

void logout() {
    user = "";
}