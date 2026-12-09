// 11427107 陳宥森 11427108 蔡倚芯

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ==========================================
// 1. Pokemon Data Structure
// ==========================================

struct Pokemon {
    int id;
    string name;
    string type1;
    string type2;
    int total;
    int hp;
    int attack;
    int defense;
    int spAttack;
    int spDefense;
    int speed;
    int generation;
    string legendary;
};

// ==========================================
// 2. Binary Search Tree
// ==========================================

class BST {

private:

    // 節點只能儲存生命值和編號
    struct Node {
        int hp;
        vector<int> ids;  // 儲存相同 HP 的寶可夢編號
        Node* left;
        Node* right;

        Node(int h, int id) {
            hp = h;
            ids.push_back(id);
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    // 寶可夢資料依照 HP 大小，放進正確的位置
    void insert(Node*& node, int hp, int id) {

        // 目前走到的位置是空的，就建立新節點
        if (node == nullptr) {
            node = new Node(hp, id);
            return;
        }

        if (hp < node->hp) {
            insert(node->left, hp, id);   // 改成檢查左邊的節點
        } else if (hp > node->hp) {
            insert(node->right, hp, id);  // 檢查右邊的節點
        } else {
            node->ids.push_back(id);  // Same HP: store ID in the same node.
        }
    }

    // 計算二元搜尋樹的高度
    int getHeight(Node* node) const {

        // Base case
        if (node == nullptr) {
            return 0;
        }

        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);

        return 1 + max(leftHeight, rightHeight);  // H = 1 + max(H_L, H_R)
    }

    // 釋放動態配置的記憶體 (Postorder Traversal)
    void clear(Node* node) {

        if (node == nullptr) {
            return;
        }

        clear(node->left);
        clear(node->right);

        delete node;
    }

    // Range search in descending HP order.
    void rangeSearch(
        Node* node,
        int low,
        int high,
        vector<int>& result,
        int& visited
    ) const {

        if (node == nullptr) {
            return;
        }

        // Count this visited node.
        visited++;

        if (node->hp > high) {

            // Only the left subtree may contain valid records.
            rangeSearch(node->left, low, high, result, visited);

        }
        else if (node->hp < low) {

            // Only the right subtree may contain valid records.
            rangeSearch(node->right, low, high, result, visited);

        }
        else {

            // HP is within the range.
            // Search right first for descending order.
            rangeSearch(node->right, low, high, result, visited);

            // IDs were inserted in original file order.
            for (size_t i = 0; i < node->ids.size(); i++) {
                result.push_back(node->ids[i]);
            }

            // Then search left.
            rangeSearch(node->left, low, high, result, visited);
        }
    }

public:

    BST() {
        root = nullptr;
    }

    ~BST() {
        clear(root);
    }

    // Prevent accidental shallow copying.
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(int hp, int id) {
        insert(root, hp, id);
    }

    int height() const {
        return getHeight(root);
    }

    void searchRange(
        int low,
        int high,
        vector<int>& result,
        int& visited
    ) const {

        result.clear();
        visited = 0;

        rangeSearch(root, low, high, result, visited);
    }

    void reset() {
        clear(root);
        root = nullptr;
    }

    bool empty() const {
        return root == nullptr;
    }
};

// ==========================================
// 3. Read Pokemon File
// ==========================================

bool readFile(
    const string& filename,
    vector<Pokemon>& pokemonList
) {

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "File could not be opened.\n";
        return false;
    }

    pokemonList.clear();

    string line;

    // Skip the first line (column names).
    getline(file, line);

    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        vector<string> fields;

        string field;

        while (getline(ss, field, '\t')) {
            fields.push_back(field);
        }

        // Handle a possible missing final field.
        while (fields.size() < 13) {
            fields.push_back("");
        }

        if (fields.size() < 13) {
            continue;
        }

        try {

            Pokemon p;

            p.id = stoi(fields[0]);
            p.name = fields[1];
            p.type1 = fields[2];
            p.type2 = fields[3];
            p.total = stoi(fields[4]);
            p.hp = stoi(fields[5]);
            p.attack = stoi(fields[6]);
            p.defense = stoi(fields[7]);
            p.spAttack = stoi(fields[8]);
            p.spDefense = stoi(fields[9]);
            p.speed = stoi(fields[10]);
            p.generation = stoi(fields[11]);
            p.legendary = fields[12];

            // Remove possible carriage return.
            if (!p.legendary.empty() &&
                p.legendary.back() == '\r') {
                p.legendary.pop_back();
            }

            pokemonList.push_back(p);

        }
        catch (...) {

            cout << "Invalid data format in file.\n";
            pokemonList.clear();
            file.close();
            return false;
        }
    }

    file.close();

    return !pokemonList.empty();
}

// ==========================================
// 4. Find Pokemon by ID
// ==========================================

const Pokemon* findPokemon(
    const vector<Pokemon>& pokemonList,
    int id
) {

    // Original file is sorted by ID.
    // Use binary search to find the corresponding record.

    int left = 0;
    int right = static_cast<int>(pokemonList.size()) - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        if (pokemonList[mid].id == id) {
            return &pokemonList[mid];
        }
        else if (pokemonList[mid].id < id) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return nullptr;
}

// ==========================================
// 5. Task 1: Build HP BST
// ==========================================

void task1(
    const vector<Pokemon>& pokemonList,
    BST& tree
) {

    cout << "\n";

    // Display four specified fields.
    cout << left
         << setw(10) << ""
         << setw(12) << "#"
         << setw(32) << "Name"
         << setw(22) << "Type 1"
         << "HP\n";

    for (size_t i = 0; i < pokemonList.size(); i++) {

        const Pokemon& p = pokemonList[i];

        cout << left
             << "[" << setw(8) << i + 1 << "]"
             << setw(12) << p.id
             << setw(32) << p.name
             << setw(22) << p.type1
             << p.hp << "\n";
    }

    // Build BST using HP as the search key.
    tree.reset();

    for (size_t i = 0; i < pokemonList.size(); i++) {

        tree.insert(
            pokemonList[i].hp,
            pokemonList[i].id
        );
    }

    cout << "HP tree height = "
         << tree.height() << "\n";
}

// ==========================================
// 6. Task 2: HP Range Search
// ==========================================

void task2(
    const vector<Pokemon>& pokemonList,
    const BST& tree
) {

    if (tree.empty()) {
        cout << "Please build the HP BST first.\n";
        return;
    }

    int low, high;

    cout << "\nInput the range of HP: ";

    if (!(cin >> low >> high)) {

        cout << "Invalid input.\n";

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        return;
    }

    if (low > high) {
        swap(low, high);
    }

    vector<int> result;

    int visited = 0;

    // Search the BST.
    tree.searchRange(
        low,
        high,
        result,
        visited
    );

    // No records found.
    if (result.empty()) {

        cout << "No record was found in the specified range.\n";

        cout << "Number of visited nodes = "
             << visited << "\n";

        return;
    }

    // Display seven specified fields.
    cout << "\n";

    cout << left
         << setw(10) << ""
         << setw(10) << "#"
         << setw(22) << "Name"
         << setw(16) << "Type 1"
         << setw(12) << "Total"
         << setw(10) << "HP"
         << setw(12) << "Attack"
         << "Defense\n";

    int sequence = 1;

    for (size_t i = 0; i < result.size(); i++) {

        const Pokemon* p = findPokemon(
            pokemonList,
            result[i]
        );

        if (p == nullptr) {
            continue;
        }

        cout << left
             << "[" << setw(8) << sequence++ << "]"
             << setw(10) << p->id
             << setw(22) << p->name
             << setw(16) << p->type1
             << setw(12) << p->total
             << setw(10) << p->hp
             << setw(12) << p->attack
             << p->defense << "\n";
    }

    cout << "Number of visited nodes = "
         << visited << "\n";
}

// ==========================================
// 7. Main Menu
// ==========================================

int main() {

    vector<Pokemon> pokemonList;

    BST tree;

    int choice;

    bool dataLoaded = false;

    while (true) {

        cout << "*** (^o^) Data Structure (^_^) ***\n";
        cout << "** Binary Search Tree on Pokemon *\n";
        cout << "* 0. QUIT                        *\n";
        cout << "* 1. Read a file to build HP BST *\n";
        cout << "* 2. Range search on HP field    *\n";
        cout << "**********************************\n";

        cout << "Input a choice(0, 1, 2): ";

        if (!(cin >> choice)) {

            cout << "Invalid input.\n";

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            continue;
        }

        // Quit.
        if (choice == 0) {

            cout << "Program terminated.\n";
            break;
        }

        // Task 1.
        else if (choice == 1) {

            int fileNumber;

            cout << "\nInput a file number [0: quit]: ";

            if (!(cin >> fileNumber)) {

                cout << "Invalid file number.\n";

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                continue;
            }

            if (fileNumber == 0) {
                continue;
            }

            if (fileNumber < 0) {
                cout << "Invalid file number.\n";
                continue;
            }

            string filename =
                "input" + to_string(fileNumber) + ".txt";

            if (readFile(filename, pokemonList)) {

                tree.reset();

                task1(pokemonList, tree);

                dataLoaded = true;
            }
            else {

                dataLoaded = false;
            }
        }

        // Task 2.
        else if (choice == 2) {

            if (!dataLoaded) {

                cout << "Please read a file first.\n";

            }
            else {

                task2(pokemonList, tree);

            }
        }

        else {

            cout << "Command does not exist!\n";

        }

        cout << "\n";
    }

    return 0;
}
