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

    // 釋放動態配置的記憶體
    // Postorder Traversal 左 → 右 → root
    void clear(Node* node) {

        if (node == nullptr) {
            return;
        }

        clear(node->left);
        clear(node->right);

        delete node;
    }

    // 跳過不符合範圍的子樹
    void rangeSearch(
        Node* node,
        int low,
        int high,
        vector<int>& result,  // 儲存符合範圍的ID
        int& visited
    ) const {

        if (node == nullptr) {
            return;
        }

        visited++;  // NULL 不會被計算進 visited

        if (node->hp > high) {

            // BST左邊一定比右邊小，搜尋左子樹
            rangeSearch(node->left, low, high, result, visited);

        } else if (node->hp < low) {

            rangeSearch(node->right, low, high, result, visited);

        } else {

            // 先搜尋右邊 確保結果按照 HP 由大到小排列
            rangeSearch(node->right, low, high, result, visited);

            // 讀取目前節點中的所有 ID
            for (size_t i = 0; i < node->ids.size(); i++) {
                result.push_back(node->ids[i]);
            }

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

    // 避免 BST 被直接複製
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // Overloading
    void insert(int hp, int id) {
        insert(root, hp, id);  // private
    }

    int height() const {
        return getHeight(root);  // private
    }

    void searchRange(
        int low,
        int high,
        vector<int>& result,
        int& visited
    ) const {

        result.clear();  // 清除搜尋結果 ID
        visited = 0;
        rangeSearch(root, low, high, result, visited);
    }

    void reset() {  // 清除整個 BST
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

// 將字串轉成整數
bool toInteger(const string& text, int& value) {

    if (text.empty()) {
        return false;
    }

    try {
        size_t pos = 0;  // 實際讀取的字元數量
        int number = stoi(text, &pos);  // 字串轉整數

        // 必須確認整個字串都是整數
        if (pos != text.size()) {
            return false;
        }

        value = number;
        return true;
    }
    catch (...) {
        return false;
    }
}


// 解析一筆 Pokemon 資料
bool parsePokemon(const string& line, Pokemon& p) {

    stringstream ss(line);
    vector<string> fields;
    string field;

    // Pokemon 檔案使用 Tab 分隔欄位
    while (getline(ss, field, '\t')) {
        fields.push_back(field);
    }

    // 欄位數量必須是 13 個
    if (fields.size() != 13) {
        return false;
    }

    // 移除最後一個欄位可能帶有的換行符號
    if (!fields[12].empty() && fields[12].back() == '\r') {
        fields[12].pop_back();
    }

    Pokemon temp;

    // 檢查所有數字欄位
    if (!toInteger(fields[0], temp.id) ||
        !toInteger(fields[4], temp.total) ||
        !toInteger(fields[5], temp.hp) ||
        !toInteger(fields[6], temp.attack) ||
        !toInteger(fields[7], temp.defense) ||
        !toInteger(fields[8], temp.spAttack) ||
        !toInteger(fields[9], temp.spDefense) ||
        !toInteger(fields[10], temp.speed) ||
        !toInteger(fields[11], temp.generation)) {
        return false;
    }

    // 文字欄位直接存入，Type 2 可以是空字串
    temp.name = fields[1];
    temp.type1 = fields[2];
    temp.type2 = fields[3];
    temp.legendary = fields[12];

    p = temp;
    return true;
}


// 讀取 Pokemon 資料檔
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
    int lineNumber = 0;
    bool headerFound = false;

    while (getline(file, line)) {

        lineNumber++;

        // 跳過第一行欄位名稱
        if (!headerFound) {
            headerFound = true;
            continue;
        }

        // 跳過空白行
        if (line.empty()) {
            continue;
        }

        Pokemon pokemon;

        // 單筆資料解析成功才放進 vector
        if (parsePokemon(line, pokemon)) {
            pokemonList.push_back(pokemon);
        }
        else {
            cout << "Warning: invalid data at line "
                 << lineNumber << ", skipped.\n";
        }
    }

    file.close();

    if (!headerFound) {
        cout << "File is empty.\n";
        return false;
    }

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

            while (true) {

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

                // Enter 0 to return to the main menu.
                if (fileNumber == 0) {
                    break;
                }

                if (fileNumber < 0) {
                    cout << "Invalid file number.\n";
                    continue;
                }

                string filename =
                    "input" + to_string(fileNumber) + ".txt";

                ifstream testFile(filename);

                if (!testFile.is_open()) {
                    cout << "\n### " << filename
                         << " does not exist! ###\n";
                    continue;
                }

                testFile.close();

                if (readFile(filename, pokemonList)) {

                    tree.reset();

                    task1(pokemonList, tree);

                    dataLoaded = true;
                    break;
                }
                else {

                    dataLoaded = false;
                    cout << "\n### Invalid or empty data file! ###\n";
                }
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
