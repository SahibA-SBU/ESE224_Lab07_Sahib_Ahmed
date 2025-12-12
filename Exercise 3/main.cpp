#include <iostream>
using namespace std;


struct Character {
    int id;
    string name;
    Character* next;
    Character(int i, const string& n): id(i), name(n), next(nullptr) {}
};

Character* createCharacter(int id, const string& name) {
    return new Character(id, name); 
}

void joinCharacter(Character*& head, Character*& tail, const string& name, int& count) {
    Character* node = createCharacter(++count, name);
    if (!head) head = tail = node;
    else { tail->next = node; tail = node; }
    cout << "[JOIN] Added: (" << node->id << ") " << node->name << "\n";
}

void showRoster(const Character* head) {
    cout << "[SHOW] Current Roster:\n";
    const Character* p = head;
    if (!p) { cout << "NULL\n"; return; }
    while (p) {
        cout << "(" << p->id << ") " << p->name << " -> ";
        p = p->next;
    }
    cout << "NULL\n";
}

void reorderRoster(Character*& head) {
    if (!head || !head->next) { cout << "[REORDER] Done.\n"; return; }

    Character* oddH = nullptr; 
    Character* oddT = nullptr;
    Character* evenH = nullptr;
    Character* evenT = nullptr;
    Character* p = head;
    int i = 1;

    while (p) {
        Character* nxt = p->next;
        p->next = nullptr;
        if (i % 2 == 1) {
            if (!oddH) oddH = oddT = p;
            else { oddT->next = p; oddT = p; }
        } else {
            if (!evenH) evenH = evenT = p;
            else { evenT->next = p; evenT = p; }
        }
        p = nxt;
        i++;
    }

    if (oddT) oddT->next = evenH;
    head = oddH ? oddH : evenH;

    cout << "[REORDER] Done.\n";
}

void clearRoster(Character*& head) {
    while (head) {
        Character* t = head->next;
        delete head; 
        head = t;
    }
    cout << "[CLEAR] Roster cleared.\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cout << "Enter number of commands: ";
    if (!(cin >> Q)) return 0;
    cout << "\n--- Executing Commands ---\n\n";

    string dummy; getline(cin, dummy);
    Character* head = nullptr;
    Character* tail = nullptr;
    int count = 0;

    for (int i = 0; i < Q; i++) {
        string line;
        getline(cin, line);
        if (line.size() == 0) { i--; continue; }

        if (line.rfind("JOIN ", 0) == 0) {
            string name = line.substr(5);
            joinCharacter(head, tail, name, count);
        } 
        else if (line == "SHOW") {
            showRoster(head);
        } 
        else if (line == "REORDER") {
            reorderRoster(head);
        } 
        else if (line == "CLEAR") {
            clearRoster(head);
            tail = nullptr;
            count = 0;
        }

        if (i != Q - 1) cout << "\n";
    }

    cout << "\n--- Session End ---\n";
    clearRoster(head);
    return 0;
}
