#include <bits/stdc++.h>
using namespace std;

struct Account { int id; string name; double balance; };
const string DB_FILE = "accounts.csv";

vector<Account> load_accounts() {
    vector<Account> accs;
    ifstream in(DB_FILE);
    if (!in.good()) return accs;
    string line; getline(in, line);
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token; Account a;
        getline(ss, token, ','); a.id = stoi(token);
        getline(ss, token, ','); a.name = token;
        getline(ss, token, ','); a.balance = stod(token);
        accs.push_back(a);
    }
    return accs;
}

void save_accounts(const vector<Account>& accs) {
    ofstream out(DB_FILE);
    out << "id,name,balance\n";
    for (auto &a : accs) {
        out << a.id << "," << a.name << "," << fixed << setprecision(2) << a.balance << "\n";
    }
}

int next_id(const vector<Account>& accs) {
    int mx = 0; for (auto &a: accs) mx = max(mx, a.id); return mx + 1;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    vector<Account> accounts = load_accounts();
    cout << "=== C++ Bank Management System ===\n";
    while (true) {
        cout << "\n1) Create account\n2) Deposit\n3) Withdraw\n4) Show balance\n5) List accounts\n6) Exit\nChoice: ";
        int ch; if (!(cin >> ch)) break;
        if (ch == 1) {
            cout << "Enter name: "; string name; cin.ignore(); getline(cin, name);
            cout << "Initial deposit (optional, default 0): "; string s; getline(cin, s);
            double initial = s.empty() ? 0.0 : stod(s);
            Account a{next_id(accounts), name, initial}; accounts.push_back(a);
            save_accounts(accounts); cout << "Account created with ID " << a.id << " and balance $" << a.balance << "\n";
        } else if (ch == 2) {
            cout << "Enter account ID: "; int id; cin >> id;
            cout << "Amount to deposit: "; double amt; cin >> amt;
            bool ok=false; for (auto &a: accounts) if (a.id==id){ a.balance+=amt; ok=true; break; }
            if (ok){ save_accounts(accounts); cout << "Deposit successful.\n"; } else cout << "Account not found.\n";
        } else if (ch == 3) {
            cout << "Enter account ID: "; int id; cin >> id;
            cout << "Amount to withdraw: "; double amt; cin >> amt;
            bool ok=false; for (auto &a: accounts) if (a.id==id){ if (a.balance>=amt){ a.balance-=amt; ok=true; } break; }
            if (ok){ save_accounts(accounts); cout << "Withdrawal successful.\n"; } else cout << "Insufficient funds or account not found.\n";
        } else if (ch == 4) {
            cout << "Enter account ID: "; int id; cin >> id;
            bool ok=false; for (auto &a: accounts) if (a.id==id){ cout << "Balance for " << a.name << " (ID " << a.id << "): $" << fixed << setprecision(2) << a.balance << "\n"; ok=true; break; }
            if (!ok) cout << "Account not found.\n";
        } else if (ch == 5) {
            cout << "ID, Name, Balance\n"; for (auto &a: accounts) cout << a.id << ", " << a.name << ", $" << fixed << setprecision(2) << a.balance << "\n";
        } else if (ch == 6) { cout << "Goodbye!\n"; break; } else { cout << "Invalid choice.\n"; }
    } return 0;
}
