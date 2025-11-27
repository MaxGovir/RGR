#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;


bool is_valid(const string& str) {

    int state = 0;
    int i = 0;

    if (str.empty()) {
        return false;
    }

    while (i < str.length() && state != 5) {
        char ch = str[i];

        switch (state) {
        case 0:
            if (ch == '~') {
                state = 1;
            }
            else {
                return false;
            }
            break;

        case 1:
            if (isdigit(ch)) {
                state = 2;
            }
            else {
                return false;
            }
            break;

        case 2:
            if (isdigit(ch)) {
                state = 2;
            }
            else if (ch == '&' || ch == '*') {
                state = 3;
            }
            else {
                return false;
            }
            break;

        case 3:
            if (isupper(ch)) {
                state = 4;
            }
            else {
                return false;
            }
            break;

        case 4:
            if (isupper(ch)) {
                state = 4;
            }
            else if (ch == '~') {
                state = 5;
            }
            else {
                return false;
            }
            break;
        }

        i++;
    }

    return state == 5;
}

int main() {
    vector<pair<string, bool>> tests = {
        {"~033348&PT~", true},
        {"~0*S~", true},
        {"~53&5666~", true},
        {"~53&~", false},
        {"~123*ABC~", true},
        {"~9&Z~", true},
        {"~1A*B~", false},
        {"~123&~", false},
        {"033348&PT~", false}
    };

    cout << "Pattern: ~[0-9]+[&*][A-Z]+~" << endl;

    for (const auto& t : tests) {
        bool res = is_valid(t.first);
        string stat = (res == t.second) ? "PASS" : "FAIL";
        cout << "[" << stat << "] Chain: " << t.first
            << " -> Res: " << (res ? "TRUE" : "FALSE")
            << " (Exp: " << (t.second ? "TRUE" : "FALSE") << ")" << endl;
    }

    return 0;
}
