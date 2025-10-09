#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <sstream>
using namespace std;

// Rule structure
struct Rule {
    set<string> antecedents;  // IF part
    string consequent;        // THEN part
};

// Recursive Backward Chaining function
bool backwardChaining(string goal, vector<Rule>& rules, set<string>& facts, set<string>& visited) {
    cout << "TRY PROVING: " << goal << endl;

    // If goal already known
    if (facts.find(goal) != facts.end()) {
        cout << "KNOWN FACT: " << goal << endl;
        cout << "-> antecedent PROVED: " << goal << endl;
        return true;
    }

    // Avoid infinite loops
    if (visited.find(goal) != visited.end())
        return false;
    visited.insert(goal);

    // Try each rule that concludes the goal
    for (auto& rule : rules) {
        if (rule.consequent == goal) {
            cout << "Try rule: ";
            int count = 0;
            for (auto& a : rule.antecedents) {
                if (count > 0) cout << " ∧ ";
                cout << a;
                count++;
            }
            cout << " ⇒ " << rule.consequent << endl;

            bool allProved = true;
            for (auto& cond : rule.antecedents) {
                if (!backwardChaining(cond, rules, facts, visited)) {
                    allProved = false;
                    break;
                } else {
                    cout << "-> antecedent PROVED: " << cond << endl;
                }
            }

            if (allProved) {
                cout << "RULE SUCCEEDED -> proved: " << goal << endl;
                facts.insert(goal);
                return true;
            }
        }
    }

    return false;
}

int main() {
    int numRules;
    cout << "Enter number of rules: ";
    cin >> numRules;
    cin.ignore();

    vector<Rule> rules;
    cout << "\nEnter rules in format (space-separated antecedents) => consequent\n";
    cout << "Example: Fever Cough => ViralInfection\n\n";

    for (int i = 0; i < numRules; ++i) {
        string line;
        cout << "Rule " << i + 1 << ": ";
        getline(cin, line);

        Rule r;
        string antecedentPart, consequentPart;
        size_t pos = line.find("=>");
        if (pos != string::npos) {
            antecedentPart = line.substr(0, pos);
            consequentPart = line.substr(pos + 2);
        }

        stringstream ss(antecedentPart);
        string token;
        while (ss >> token)
            r.antecedents.insert(token);

        stringstream ss2(consequentPart);
        ss2 >> r.consequent;

        rules.push_back(r);
    }

    cout << "\nEnter known facts (space-separated): ";
    string factsLine;
    getline(cin, factsLine);
    set<string> facts;
    string fact;
    stringstream fs(factsLine);
    while (fs >> fact)
        facts.insert(fact);

    cout << "Enter goal to prove: ";
    string goal;
    cin >> goal;
    cout << endl;

    // Backward chaining reasoning
    set<string> visited;
    bool result = backwardChaining(goal, rules, facts, visited);

    cout << endl;
    if (result)
        cout << "Result: PROVED for goal: " << goal << endl;
    else
        cout << "Result: CANNOT PROVE goal: " << goal << endl;

    cout << "Final facts: ";
    for (auto& f : facts) cout << f << " ";
    cout << endl;

    return 0;
}
