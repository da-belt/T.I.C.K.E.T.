#include <iostream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// Seat Object
struct Seat {
    string seatID;
    int row;
    int num;
    bool isAvailable;
    string customerName;
    Seat(string id = "", int r = 0, int n = 0)
        : seatID(id), row(r), num(n), isAvailable(true), customerName("") {
    }
};

// AVL Tree Node
struct Node {
    Seat data;
    Node* left;
    Node* right;
    int height;

    Node(Seat s) : data(s), left(NULL), right(NULL), height(1) {}
};

// AVL Tree Functions
int h(Node* n) { return n ? n->height : 0; }
int bal(Node* n) { return n ? h(n->left) - h(n->right) : 0; }
int max(int a, int b) { return a > b ? a : b; }

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    y->height = max(h(y->left), h(y->right)) + 1;
    x->height = max(h(x->left), h(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    x->height = max(h(x->left), h(x->right)) + 1;
    y->height = max(h(y->left), h(y->right)) + 1;

    return y;
}

bool isLess(const Seat& a, const Seat& b) {
    if (a.row != b.row) return a.row < b.row;
    return a.num < b.num;
}

Node* insert(Node* root, Seat s) {
    if (!root) return new Node(s);

    if (isLess(s, root->data))
        root->left = insert(root->left, s);
    else
        root->right = insert(root->right, s);

    root->height = 1 + max(h(root->left), h(root->right));

    int b = bal(root);

    if (b > 1 && isLess(s, root->left->data))
        return rightRotate(root);
    if (b < -1 && !isLess(s, root->right->data))
        return leftRotate(root);
    if (b > 1 && !isLess(s, root->left->data)) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (b < -1 && isLess(s, root->right->data)) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

Node* search(Node* root, int row, int num) {
    if (!root) return NULL;
    if (root->data.row == row && root->data.num == num)
        return root;
    if (row < root->data.row || (row == root->data.row && num < root->data.num))
        return search(root->left, row, num);
    return search(root->right, row, num);
}

// Graph (Adjacency List)
map<string, vector<string>> graph;

// Hash Table
unordered_map<string, Seat*> table;

// Undo Stack
struct Action {
    string type;
    string seatID;
    string customer;
};

void printTree(Node* root) {
    if (!root) return;
    printTree(root->left);

    cout << root->data.seatID << " - ";

    if (table.count(root->data.seatID)) {
        Seat* s = table[root->data.seatID];
        if (s->isAvailable) cout << "Available\n";
        else cout << "Taken by " << s->customerName << "\n";
    }
    else {
        if (root->data.isAvailable) cout << "Available\n";
        else cout << "Taken by " << root->data.customerName << "\n";
    }

    printTree(root->right);
}

int convertRow(char r) { return (r - 'A') + 1; }

string makeID(char r, int n) {
    return string(1, r) + to_string(n);
}

int main() {

    Node* root = NULL;
    vector<Seat*> seats;
    stack<Action> undo;
    queue<string> notifications;

    int ROWS = 5;
    int COLS = 6;
    string stinkyID = "";

    // Build seats
    for (char r = 'A'; r < 'A' + ROWS; r++) {
        for (int n = 1; n <= COLS; n++) {

            string id = makeID(r, n);
            Seat* s = new Seat(id, convertRow(r), n);
            seats.push_back(s);
            table[id] = s;

            root = insert(root, *s);

            if (n > 1) graph[id].push_back(makeID(r, n - 1));
            if (n < COLS) graph[id].push_back(makeID(r, n + 1));
        }
    }

    // Random Stinky Joe assignment
    srand(static_cast<unsigned int>(time(NULL)));
    if (!seats.empty()) {
        int idx = rand() % seats.size();
        Seat* sj = seats[idx];
        sj->isAvailable = false;
        sj->customerName = "Stinky Joe";
        stinkyID = sj->seatID;
        notifications.push("Stinky Joe reserved " + sj->seatID + "!");
    }

    // Welcome Screen
    int movieChoice = 0;
    while (movieChoice < 1 || movieChoice > 3) {
        cout << "\n============== WELCOME TO THE MOVIE THEATER ==============\n";
        cout << "Please choose a movie:\n";
        cout << "1. Generic Hallmark Romance Story (showing in 15 minutes)\n";
        cout << "2. Totally Awesome Movie Title (showing in 30 minutes)\n";
        cout << "3. Shrek (showing in 45 minutes)\n";
        cout << "==========================================================\n";
        cout << "Your choice: ";
        cin >> movieChoice;

        if (movieChoice < 1 || movieChoice > 3)
            cout << "Invalid choice. Please select 1, 2, or 3.\n";
    }

    cout << "\nYou selected: ";
    if (movieChoice == 1) cout << "Generic Hallmark Romance Story\n";
    if (movieChoice == 2) cout << "Totally Awesome Movie Title\n";
    if (movieChoice == 3) cout << "Shrek\n";

    cout << "Enjoy the show!\n\n";

    // Main Menu
    int choice;
    while (true) {
        cout << "\n=== MOVIE THEATER MENU ===\n";
        cout << "1. Show Seating Chart\n";
        cout << "2. Reserve Seat\n";
        cout << "3. Cancel Seat\n";
        cout << "4. Undo Last Action\n";
        cout << "5. Show Neighboring Seats\n";
        cout << "6. Show Notifications\n";
        cout << "7. Reserve Random Seat\n";
        cout << "8. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cout << "\n";

        if (choice == 1) {
            printTree(root);
        }

        else if (choice == 2) {
            string id, name;
            cout << "Enter Seat ID (ex: B3): ";
            cin >> id;

            if (!table.count(id)) {
                cout << "Invalid seat.\n";
                continue;
            }

            Seat* s = table[id];
            if (!s->isAvailable) {
                cout << "Seat already taken.\n";
                continue;
            }

            cout << "Enter your name: ";
            cin >> name;

            s->isAvailable = false;
            s->customerName = name;

            undo.push({ "reserve", id, name });
            notifications.push("Seat " + id + " reserved!");

            cout << "Reserved!\n";
        }

        else if (choice == 3) {
            string id;
            cout << "Seat ID to cancel: ";
            cin >> id;

            if (!table.count(id)) {
                cout << "Invalid.\n";
                continue;
            }

            Seat* s = table[id];
            if (s->isAvailable) {
                cout << "Seat already empty.\n";
                continue;
            }

            string oldName = s->customerName;
            s->isAvailable = true;
            s->customerName = "";

            undo.push({ "cancel", id, oldName });
            cout << "Cancellation complete.\n";
        }

        else if (choice == 4) {
            if (undo.empty()) {
                cout << "Nothing to undo.\n";
                continue;
            }

            Action a = undo.top();
            undo.pop();

            Seat* s = table[a.seatID];

            if (a.type == "reserve") {
                s->isAvailable = true;
                s->customerName = "";
                cout << "Undo: reservation removed.\n";
            }
            else {
                s->isAvailable = false;
                s->customerName = a.customer;
                cout << "Undo: cancellation restored.\n";
            }
        }

        else if (choice == 5) {
            string id;
            cout << "Enter seat ID: ";
            cin >> id;

            if (!graph.count(id)) {
                cout << "Invalid.\n";
                continue;
            }

            cout << "Neighbors of " << id << ": ";
            for (string n : graph[id])
                cout << n << " ";
            cout << "\n";
        }

        else if (choice == 6) {
            cout << "Notifications:\n";
            while (!notifications.empty()) {
                cout << notifications.front() << "\n";
                notifications.pop();
            }
        }

        else if (choice == 7) {
            if (stinkyID.empty() || !graph.count(stinkyID)) {
                cout << "Stinky Joe not present or has no neighbors.\n";
                continue;
            }

            vector<string> candidates;
            for (const string& nid : graph[stinkyID]) {
                if (table.count(nid) && table[nid]->isAvailable) {
                    candidates.push_back(nid);
                }
            }

            if (candidates.empty()) {
                cout << "No available seats next to Stinky Joe.\n";
                continue;
            }

            int r = rand() % candidates.size();
            string chosen = candidates[r];

            string name;
            cout << "Enter your name: ";
            cin >> name;

            Seat* s = table[chosen];
            s->isAvailable = false;
            s->customerName = name;

            undo.push({ "reserve", chosen, name });
            notifications.push("Seat " + chosen + " reserved!");

            cout << "Reserved seat " << chosen << " for " << name << ".\n";
            cout << "You are sitting next to Stinky Joe.\n";
        }

        else if (choice == 8) {
            cout << "Enjoy your movie!\n";
            break;
        }

        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
