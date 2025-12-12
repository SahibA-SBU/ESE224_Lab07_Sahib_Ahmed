#include <iostream>
using namespace std;

class Song {
    string title, artist;
    int seconds;
    bool liked;
    Song* next;
    friend class Playlist;

public:
    Song(string t, string a, int s)
        : title(t), artist(a), seconds(s), liked(false), next(nullptr) {}

    string getTitle() const { return title; }
    string getArtist() const { return artist; }
    int getSeconds() const { return seconds; }
    bool isLiked() const { return liked; }
    void setLiked(bool v) { liked = v; }
};

string toMMSS(int s) {
    int m = s / 60, r = s % 60;
    string mm = to_string(m);
    string ss = (r < 10 ? "0" + to_string(r) : to_string(r));
    return mm + ":" + ss;
}

class Playlist {
    Song* head = nullptr;
    Song* tail = nullptr;
    Song* cur = nullptr;
    int n = 0;

public:
    ~Playlist() {
        while (head) {
            Song* t = head->next;
            delete head;
            head = t;
        }
    }

    void add(const string& t, const string& a, int s) {
        Song* node = new Song(t, a, s);
        if (!head) {
            head = tail = cur = node;
        } else {
            tail->next = node;
            tail = node;
        }
        cout << "[ADD] Added: " << t << " — " << a << " (" << toMMSS(s) << ")\n";
        n++;
    }

    void like(int idx) {
        if (idx < 0 || idx >= n) {
            cout << "[LIKE] Invalid index.\n";
            return;
        }
        Song* p = head;
        for (int i = 0; i < idx; i++) p = p->next;
        p->setLiked(true);
        cout << "[LIKE] Liked: [" << idx << "] " << p->getTitle() << "\n";
    }

    void removeAt(int idx) {
        if (idx < 0 || idx >= n) {
            cout << "[REMOVE] Invalid index.\n";
            return;
        }
        Song* prev = nullptr;
        Song* p = head;

        for (int i = 0; i < idx; i++) {
            prev = p;
            p = p->next;
        }

        if (prev) prev->next = p->next;
        else head = p->next;

        if (p == tail) tail = prev;
        if (cur == p) cur = (p->next ? p->next : head);

        cout << "[REMOVE] Removed: [" << idx << "] " << p->getTitle() << "\n";
        delete p;
        n--;

        if (n == 0) head = tail = cur = nullptr;
    }

    void skip() {
        if (!cur) {
            cout << "[SKIP] Playlist is empty.\n";
            return;
        }
        cur = (cur->next ? cur->next : head);
        cout << "[SKIP] Now playing: "
             << cur->getTitle() << " — " << cur->getArtist()
             << " (" << toMMSS(cur->getSeconds()) << ")\n";
    }

    void show() {
        cout << "[SHOW] Current Playlist:\n";
        Song* p = head;
        int i = 0;

        while (p) {
            string arrow = (p == cur ? "-> " : "   ");
            cout << arrow << "[" << i << "] "
                 << p->getTitle() << " — " << p->getArtist()
                 << "  " << toMMSS(p->getSeconds()) << "\n";
            p = p->next;
            i++;
        }

        if (n == 0) cout << "   (empty)\n";
    }

    void now() {
        if (!cur) {
            cout << "[NOW] Playlist is empty.\n";
            return;
        }
        cout << "[NOW] Now playing: "
             << cur->getTitle() << " — " << cur->getArtist()
             << " (" << toMMSS(cur->getSeconds()) << ")\n";
    }

    void stats() {
        int total = 0, liked = 0;
        Song* p = head;

        while (p) {
            total += p->getSeconds();
            if (p->isLiked()) liked++;
            p = p->next;
        }

        cout << "[STATS] Songs: " << n
             << "  Duration: " << toMMSS(total)
             << "  Liked: " << liked << "\n";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cout << "Enter number of operations: ";
    if (!(cin >> Q)) return 0;

    cout << "\n--- Executing Commands ---\n\n";
    string line;
    getline(cin, line);

    Playlist pl;

    for (int k = 0; k < Q; k++) {
        getline(cin, line);
        if (line.size() == 0) {
            k--;
            continue;
        }

        if (line.rfind("ADD ", 0) == 0) {
            string rest = line.substr(4);
            size_t p1 = rest.find('|');
            size_t p2 = rest.find('|', p1 + 1);
            string t = rest.substr(0, p1);
            string a = rest.substr(p1 + 1, p2 - p1 - 1);
            int s = stoi(rest.substr(p2 + 1));
            pl.add(t, a, s);
        }
        else if (line.rfind("LIKE ", 0) == 0) {
            int idx = stoi(line.substr(5));
            pl.like(idx);
        }
        else if (line.rfind("REMOVE ", 0) == 0) {
            int idx = stoi(line.substr(7));
            pl.removeAt(idx);
        }
        else if (line == "SKIP") {
            pl.skip();
        }
        else if (line == "SHOW") {
            pl.show();
        }
        else if (line == "NOW") {
            pl.now();
        }
        else if (line == "STATS") {
            pl.stats();
        }

        if (k < Q - 1) cout << "\n";
    }

    cout << "\n--- Session End ---\n";
    pl.stats();

    return 0;
}
