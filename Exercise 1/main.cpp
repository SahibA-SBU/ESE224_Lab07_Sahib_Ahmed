#include <iostream>
#include <vector>
#include <sstream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

vector<vector<int>> spiralMatrix(int m, int n, Node* head) {
    vector<vector<int>> a(m, vector<int>(n, -1));
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    Node* p = head;

    while (top <= bottom && left <= right) {
        for (int j = left; j <= right && p; j++) {
            a[top][j] = p->val;
            p = p->next;
        }
        top++;

        for (int i = top; i <= bottom && p; i++) {
            a[i][right] = p->val;
            p = p->next;
        }
        right--;

        if (top <= bottom) {
            for (int j = right; j >= left && p; j--) {
                a[bottom][j] = p->val;
                p = p->next;
            }
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top && p; i--) {
                a[i][left] = p->val;
                p = p->next;
            }
            left++;
        }
    }

    return a;
}

int main() {
    int m, n;
    cout << "Enter matrix dimensions (m n): ";
    if (!(cin >> m >> n)) return 0;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter linked list values separated by spaces:\n";

    string line;
    getline(cin, line);
    stringstream ss(line);
    vector<int> vals;
    int x;

    while (ss >> x) vals.push_back(x);

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int v : vals) {
        Node* node = new Node(v);
        if (!head)
            head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    cout << "\n[INFO] Generating a " << m << " x " << n << " matrix in spiral order...\n\n";

    auto ans = spiralMatrix(m, n, head);

    cout << "[OUTPUT] Generated Matrix:\n";
    for (auto& row : ans) {
        for (int j = 0; j < n; j++) {
            if (j) cout << ' ';
            cout << row[j];
        }
        cout << "\n";
    }

    while (head) {
        Node* t = head->next;
        delete head;
        head = t;
    }

    return 0;
}

//FINISHED