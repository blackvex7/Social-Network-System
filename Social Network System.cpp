
#include <iostream>
#include <string>
#include <limits>
using namespace std;

class socialnetwork {
private:
    static const int maxusers = 100;
    string names[maxusers];
    bool friends[maxusers][maxusers];
    int total;

public:
    socialnetwork() {
        total = 0;

        for (int i = 0; i < maxusers; i++) {
            for (int j = 0; j < maxusers; j++) {
                friends[i][j] = false;
            }
        }
    }

    int searchuser(string name) {
        for (int i = 0; i < total; i++) {
            if (names[i] == name)
                return i;
        }
        return -1;
    }

    void adduser() {
        if (total == maxusers) {
            cout << "Network is full.\n";
            return;
        }

        string name;
        cout << "Enter username: ";
        getline(cin >> ws, name);

        if (searchuser(name) != -1) {
            cout << "User already exists.\n";
            return;
        }

        names[total] = name;
        total++;

        cout << "User registered successfully.\n";
    }

    void displayusers() {
        if (total == 0) {
            cout << "No users registered.\n";
            return;
        }

        cout << "\nRegistered Users\n";

        for (int i = 0; i < total; i++) {
            cout << i + 1 << ". " << names[i] << endl;
        }
    }

    void finduser() {
        string name;

        cout << "Enter username: ";
        getline(cin >> ws, name);

        int index = searchuser(name);

        if (index == -1)
            cout << "User not found.\n";
        else
            cout << "User found: " << names[index] << endl;
    }

    void addfriend() {
        string first, second;

        cout << "Enter first username: ";
        getline(cin >> ws, first);

        cout << "Enter second username: ";
        getline(cin >> ws, second);

        int a = searchuser(first);
        int b = searchuser(second);

        if (a == -1 || b == -1) {
            cout << "User not found.\n";
            return;
        }

        if (a == b) {
            cout << "Cannot add yourself as a friend.\n";
            return;
        }

        if (friends[a][b]) {
            cout << "Users are already friends.\n";
            return;
        }

        friends[a][b] = true;
        friends[b][a] = true;

        cout << "Friendship added successfully.\n";
    }

    void removefriend() {
        string first, second;

        cout << "Enter first username: ";
        getline(cin >> ws, first);

        cout << "Enter second username: ";
        getline(cin >> ws, second);

        int a = searchuser(first);
        int b = searchuser(second);

        if (a == -1 || b == -1) {
            cout << "User not found.\n";
            return;
        }

        if (!friends[a][b]) {
            cout << "Users are not friends.\n";
            return;
        }

        friends[a][b] = false;
        friends[b][a] = false;

        cout << "Friendship removed successfully.\n";
    }

    void displayfriends() {
        string name;

        cout << "Enter username: ";
        getline(cin >> ws, name);

        int a = searchuser(name);

        if (a == -1) {
            cout << "User not found.\n";
            return;
        }

        bool found = false;

        cout << "\nFriends of " << name << ":\n";

        for (int i = 0; i < total; i++) {
            if (friends[a][i]) {
                cout << "- " << names[i] << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No friends found.\n";
    }

    void mutualfriends() {
        string first, second;

        cout << "Enter first username: ";
        getline(cin >> ws, first);

        cout << "Enter second username: ";
        getline(cin >> ws, second);

        int a = searchuser(first);
        int b = searchuser(second);

        if (a == -1 || b == -1 || a == b) {
            cout << "Invalid users.\n";
            return;
        }

        bool found = false;

        cout << "\nMutual Friends:\n";

        for (int i = 0; i < total; i++) {
            if (friends[a][i] && friends[b][i]) {
                cout << "- " << names[i] << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No mutual friends found.\n";
    }

    void suggestfriends() {
        string name;

        cout << "Enter username: ";
        getline(cin >> ws, name);

        int start = searchuser(name);

        if (start == -1) {
            cout << "User not found.\n";
            return;
        }

        int queue[maxusers];
        int distance[maxusers];
        int front = 0, rear = 0;

        for (int i = 0; i < total; i++)
            distance[i] = -1;

        queue[rear++] = start;
        distance[start] = 0;

        while (front < rear) {
            int current = queue[front++];

            if (distance[current] == 2)
                continue;

            for (int i = 0; i < total; i++) {
                if (friends[current][i] && distance[i] == -1) {
                    distance[i] = distance[current] + 1;
                    queue[rear++] = i;
                }
            }
        }

        bool found = false;

        cout << "\nSuggested Friends:\n";

        for (int i = 0; i < total; i++) {
            if (distance[i] == 2) {
                cout << "- " << names[i] << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No suggestions available.\n";
    }
};

int main() {
    socialnetwork network;
    int choice;

    do {
        cout << "\n================================\n";
        cout << "     SOCIAL NETWORK SYSTEM\n";
        cout << "================================\n";
        cout << "1. Register User\n";
        cout << "2. Display Users\n";
        cout << "3. Search User\n";
        cout << "4. Add Friend\n";
        cout << "5. Remove Friend\n";
        cout << "6. Display Friends\n";
        cout << "7. Mutual Friends\n";
        cout << "8. Friend Suggestions\n";
        cout << "9. Exit\n";
        cout << "================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1:
            network.adduser();
            break;
        case 2:
            network.displayusers();
            break;
        case 3:
            network.finduser();
            break;
        case 4:
            network.addfriend();
            break;
        case 5:
            network.removefriend();
            break;
        case 6:
            network.displayfriends();
            break;
        case 7:
            network.mutualfriends();
            break;
        case 8:
            network.suggestfriends();
            break;
        case 9:
            cout << "Thank you for using Social Network.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 9);

    return 0;
}
