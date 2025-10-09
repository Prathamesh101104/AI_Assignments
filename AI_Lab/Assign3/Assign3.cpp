#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
using namespace std;

// --- Knowledge Base ---
map<string, vector<string>> father;
map<string, vector<string>> mother;

// Convert string to lowercase
string toLowerCase(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// Remove < and > if present
string cleanInput(string s) {
    s.erase(remove(s.begin(), s.end(), '<'), s.end());
    s.erase(remove(s.begin(), s.end(), '>'), s.end());
    return s;
}

// --- Add Facts ---
void addFather(const string &f, const string &c) {
    father[toLowerCase(f)].push_back(toLowerCase(c));
}
void addMother(const string &m, const string &c) {
    mother[toLowerCase(m)].push_back(toLowerCase(c));
}

// --- Rules ---
vector<string> getChildren(const string &p) {
    string key = toLowerCase(p);
    vector<string> result;
    if (father.count(key)) result.insert(result.end(), father[key].begin(), father[key].end());
    if (mother.count(key)) result.insert(result.end(), mother[key].begin(), mother[key].end());
    return result;
}

vector<string> getSiblings(const string &name) {
    string lname = toLowerCase(name);
    vector<string> result;

    for (auto &entry : father) {
        vector<string> children = entry.second;
        if (find(children.begin(), children.end(), lname) != children.end()) {
            for (auto &c : children)
                if (c != lname && find(result.begin(), result.end(), c) == result.end())
                    result.push_back(c);
        }
    }
    for (auto &entry : mother) {
        vector<string> children = entry.second;
        if (find(children.begin(), children.end(), lname) != children.end()) {
            for (auto &c : children)
                if (c != lname && find(result.begin(), result.end(), c) == result.end())
                    result.push_back(c);
        }
    }
    return result;
}

vector<string> getGrandchildren(const string &gp) {
    string key = toLowerCase(gp);
    vector<string> result;
    if (father.count(key)) {
        for (auto &child : father[key]) {
            auto grandchildren = getChildren(child);
            result.insert(result.end(), grandchildren.begin(), grandchildren.end());
        }
    }
    if (mother.count(key)) {
        for (auto &child : mother[key]) {
            auto grandchildren = getChildren(child);
            result.insert(result.end(), grandchildren.begin(), grandchildren.end());
        }
    }
    return result;
}

// --- Main ---
int main() {
    // Add base facts
    addFather("Mohan", "Ram");
    addFather("Mohan", "Shyam");
    addFather("Mohan", "Gita");
    addMother("Sita", "Ram");
    addMother("Sita", "Shyam");
    addMother("Sita", "Gita");
    addFather("Shyam", "Anu");
    addFather("Shyam", "Raju");

    cout << "Family Tree Knowledge Base Parser\n";
    cout << "----------------------------------\n";
    cout << "Queries Supported:\n";
    cout << "1. children <name>\n";
    cout << "2. siblings <name>\n";
    cout << "3. grandchildren <name>\n";
    cout << "Type 'exit' to quit.\n\n";

    string line;
    while (true) {
        cout << "Enter query: ";
        getline(cin, line);

        if (line.empty()) continue; // skip blank lines
        stringstream ss(line);
        string query, name;
        ss >> query >> name;

        if (query.empty()) continue;
        query = toLowerCase(cleanInput(query));
        name = cleanInput(name);

        if (query == "exit") break;

        vector<string> res;

        if (query == "children")
            res = getChildren(name);
        else if (query == "siblings")
            res = getSiblings(name);
        else if (query == "grandchildren")
            res = getGrandchildren(name);
        else {
            cout << "Unknown query type!\n";
            continue;
        }

        if (res.empty())
            cout << name << " has no " << query << ".\n";
        else {
            cout << query << " of " << name << ": ";
            for (auto &r : res) cout << r << " ";
            cout << "\n";
        }
    }

    return 0;
}
