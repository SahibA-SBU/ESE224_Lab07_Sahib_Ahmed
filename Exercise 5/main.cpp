#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

template <class T>
struct Item {
    string name;
    T attribute;
    double value;
    Item<T>* next;
    Item(const string& n, const T& a, double v) : name(n), attribute(a), value(v), next(nullptr) {}
};

template <class T>
class GameInventory {
    Item<T>* head;
    int count;
public:
    GameInventory() : head(nullptr), count(0) {}
    ~GameInventory() { clear(); }

    void addItem(const string& name, const T& attr, const double& val) {
        Item<T>* node = new Item<T>(name, attr, val);
        node->next = head;
        head = node;
        count++;
        cout << "[ADD] " << name << " (attr=" << fixed << setprecision(2)
             << (double)attr << ", value=" << fixed << setprecision(2) << val << ")\n";
    }

    void removeMostRecentItem() {
        if (!head) { cout << "[POP] Inventory is empty.\n"; return; }
        Item<T>* t = head;
        head = head->next;
        cout << "[POP] Removed: " << t->name << "\n";
        delete t;
        count--;
    }

    void retrieveMostRecentItem() const {
        if (!head) { cout << "[PEEK] Inventory is empty.\n"; return; }
        cout << "[PEEK] " << head->name
             << " (attr=" << fixed << setprecision(2) << (double)head->attribute
             << ", value=" << fixed << setprecision(2) << head->value << ")\n";
    }

    void totalValue() const {
        double s = 0.0;
        for (Item<T>* p = head; p; p = p->next) s += p->value;
        cout << "[TOTAL] " << fixed << setprecision(2) << s << "\n";
    }

    void averageAttribute() const {
        if (count == 0) { cout << "[AVERAGE] N/A\n"; return; }
        double s = 0.0;
        for (Item<T>* p = head; p; p = p->next) s += (double)p->attribute;
        cout << "[AVERAGE] " << fixed << setprecision(2) << (s / count) << "\n";
    }

    void displayInventory() const {
        cout << "[SHOW] Inventory (most recent first):\n";
        int i = 0;
        for (Item<T>* p = head; p; p = p->next, ++i) {
            cout << "[" << i << "] " << p->name
                 << "  attr=" << fixed << setprecision(2) << (double)p->attribute
                 << "  value=" << fixed << setprecision(2) << p->value << "\n";
        }
    }

    void clear() {
        while (head) {
            Item<T>* t = head->next;
            delete head;
            head = t;
        }
        count = 0;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    if (!(cin >> Q)) return 0;
    string dummy;
    getline(cin, dummy);

    GameInventory<int> invInt;
    GameInventory<double> invDouble;
    char active = 'I';

    for (int k = 0; k < Q; ++k) {
        string line;
        getline(cin, line);
        if (line.size() == 0) { k--; continue; }

        if (line == "SWITCH INT") {
            active = 'I';
            cout << "[SWITCH] Active inventory: INT\n";
        }
        else if (line == "SWITCH DOUBLE") {
            active = 'D';
            cout << "[SWITCH] Active inventory: DOUBLE\n";
        }
        else if (line.rfind("ADD ", 0) == 0) {
            string rec = line.substr(4);
            size_t p1 = rec.find('|');
            size_t p2 = rec.find('|', p1 + 1);
            string name = rec.substr(0, p1);
            string attrS = rec.substr(p1 + 1, p2 - p1 - 1);
            string valS = rec.substr(p2 + 1);
            if (active == 'I') {
                int a = stoi(attrS);
                double v = stod(valS);
                invInt.addItem(name, a, v);
            } else {
                double a = stod(attrS);
                double v = stod(valS);
                invDouble.addItem(name, a, v);
            }
        }
        else if (line == "POP") {
            if (active == 'I') invInt.removeMostRecentItem();
            else invDouble.removeMostRecentItem();
        }
        else if (line == "PEEK") {
            if (active == 'I') invInt.retrieveMostRecentItem();
            else invDouble.retrieveMostRecentItem();
        }
        else if (line == "TOTAL") {
            if (active == 'I') invInt.totalValue();
            else invDouble.totalValue();
        }
        else if (line == "AVERAGE") {
            if (active == 'I') invInt.averageAttribute();
            else invDouble.averageAttribute();
        }
        else if (line == "SHOW") {
            if (active == 'I') invInt.displayInventory();
            else invDouble.displayInventory();
        }
        else if (line == "CLEAR") {
            if (active == 'I') invInt.clear();
            else invDouble.clear();
            cout << "[CLEAR] Done.\n";
        }

        if (k != Q - 1) cout << "\n";
    }

    return 0;
}


//FINISHED