#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <sstream>
using namespace std;

// Structure to represent a rule
struct Rule {
    set<string> antecedents; // IF conditions
    string consequent;       // THEN result
};

// Forward Chaining Algorithm
bool forwardChaining(vector<Rule>& rules, set<string>& facts, string goal) {
    bool addedNewFact;

    do {
        addedNewFact = false;
        for (auto& rule : rules) {
            // Check if all antecedents are present
            bool canApply = true;
            for (auto& cond : rule.antecedents) {
                if (facts.find(cond) == facts.end()) {
                    canApply = false;
                    break;
                }
            }

            // Apply rule if all antecedents are satisfied
            if (canApply && facts.find(rule.consequent) == facts.end()) {
                cout << "Rule fired: ";
                int count = 0;
                for (auto& cond : rule.antecedents) {
                    if (count > 0) cout << " ";
                    cout << cond;
                    count++;
                }
                cout << " => " << rule.consequent << endl;

                facts.insert(rule.consequent);
                addedNewFact = true;
            }
        }
    } while (addedNewFact);

    return facts.find(goal) != facts.end();
}

int main() {
    cout << "Output:\n\n";

    int numRules;
    cout << "Enter number of rules: ";
    cin >> numRules;
    cin.ignore();

    vector<Rule> rules;

    cout << "\nEnter rules in format (space-separated antecedents) => consequent\n";
    cout << "Example: P Q => R\n\n";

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

        // Parse antecedents
        stringstream ss(antecedentPart);
        string token;
        while (ss >> token)
            r.antecedents.insert(token);

        // Parse consequent
        stringstream ss2(consequentPart);
        ss2 >> r.consequent;

        rules.push_back(r);
    }

    // Input initial facts
    cout << "\nEnter initial facts (space-separated): ";
    string factLine;
    getline(cin, factLine);
    stringstream fs(factLine);
    set<string> facts;
    string fact;
    while (fs >> fact)
        facts.insert(fact);

    // Input goal
    string goal;
    cout << "Enter query (goal): ";
    cin >> goal;

    // Display initial facts
    cout << "\nInitial facts: ";
    for (auto& f : facts) cout << f << " ";
    cout << "\n\n";

    // Run forward chaining
    bool result = forwardChaining(rules, facts, goal);

    // Display final facts
    cout << "\nFinal facts: ";
    for (auto& f : facts) cout << f << " ";
    cout << "\n";

    // Show result
    if (result)
        cout << "\nSUCCESS: Query " << goal << " is derived!" << endl;
    else
        cout << "\nFAILURE: Query " << goal << " cannot be derived!" << endl;

    return 0;
}
