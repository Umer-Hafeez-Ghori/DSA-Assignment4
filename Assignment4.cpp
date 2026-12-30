#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>

using namespace std;

void displayBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    cout << "========================================================" << endl;
    cout << "DATA STRUCTURES AND ALGORITHMS" << endl;
    cout << "ASSIGNMENT 4" << endl;
    cout << "Student Name: Umer Hafeez Ghori" << endl;
    cout << "Roll Number : F24-0904" << endl;
    cout << "Date        : " << setfill('0') << setw(2) << ltm->tm_mday << "-"
         << setw(2) << (1 + ltm->tm_mon) << "-" << (1900 + ltm->tm_year) << endl;
    cout << "Time        : " << setw(2) << ltm->tm_hour << ":"
         << setw(2) << ltm->tm_min << ":" << setw(2) << ltm->tm_sec << endl;
    cout << "========================================================" << endl << endl;
}

// -------------------- PART 1: Hash Tables (Chaining & Linear Probing) --------------------
const int M = 15; // 11 + (04 mod 5) = 15
const int RR = 4;

int hashFunction(string key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++) sum += (unsigned char)key[i];
    return (sum + RR) % M;
}

struct HashNode {
    string key;
    HashNode* next;
    HashNode(string k) : key(k), next(nullptr) {}
};

class ChainingHashTable {
private:
    HashNode* table[M];
    int count;
public:
    ChainingHashTable() : count(0) {
        for (int i = 0; i < M; i++) table[i] = nullptr;
    }
    void insert(string key) {
        int idx = hashFunction(key);
        if (table[idx] != nullptr) cout << "  [Chaining Collision] '" << key << "' collided at index " << idx << endl;
        HashNode* node = new HashNode(key);
        node->next = table[idx];
        table[idx] = node;
        count++;
    }
    bool search(string key) {
        int idx = hashFunction(key);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            if (curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }
    bool remove(string key) {
        int idx = hashFunction(key);
        HashNode* curr = table[idx];
        HashNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) table[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "]: ";
            HashNode* curr = table[i];
            if (!curr) cout << "NULL";
            while (curr) {
                cout << "[" << curr->key << "] -> ";
                curr = curr->next;
            }
            if (table[i]) cout << "NULL";
            cout << endl;
        }
        cout << "  Load Factor: " << count << "/" << M << " = " << fixed << setprecision(2) << (double)count / M << endl;
    }
};

class LinearProbingHashTable {
private:
    string table[M];
    bool occupied[M];
    int collisions;
public:
    LinearProbingHashTable() : collisions(0) {
        for (int i = 0; i < M; i++) { table[i] = ""; occupied[i] = false; }
    }
    void insert(string key) {
        int idx = hashFunction(key);
        int orig = idx;
        int localCol = 0;
        while (occupied[idx]) {
            collisions++;
            localCol++;
            idx = (idx + 1) % M;
        }
        if (localCol > 0) {
            cout << "  [Linear Probing Collision] '" << key << "' hash=" << orig
                 << " -> placed at " << idx << " (" << localCol << " probes)" << endl;
        }
        table[idx] = key;
        occupied[idx] = true;
    }
    void display() {
        for (int i = 0; i < M; i++) {
            cout << "  [" << setw(2) << i << "]: " << (occupied[i] ? table[i] : "<EMPTY>") << endl;
        }
        cout << "  Total Insertion Collisions: " << collisions << endl;
    }
};

// -------------------- PART 2: Binary Search Tree --------------------
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

BSTNode* insertBST(BSTNode* root, int key) {
    if (!root) return new BSTNode(key);
    if (key < root->key) root->left = insertBST(root->left, key);
    else if (key > root->key) root->right = insertBST(root->right, key);
    return root;
}

void inorder(BSTNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void preorder(BSTNode* root) {
    if (!root) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(BSTNode* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

int treeHeight(BSTNode* root) {
    if (!root) return -1;
    int lh = treeHeight(root->left);
    int rh = treeHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int findMin(BSTNode* root) {
    while (root && root->left) root = root->left;
    return root ? root->key : -1;
}

int findMax(BSTNode* root) {
    while (root && root->right) root = root->right;
    return root ? root->key : -1;
}

bool searchBST(BSTNode* root, int target) {
    if (!root) return false;
    if (root->key == target) return true;
    return target < root->key ? searchBST(root->left, target) : searchBST(root->right, target);
}

BSTNode* deleteBST(BSTNode* root, int key) {
    if (!root) return nullptr;
    if (key < root->key) root->left = deleteBST(root->left, key);
    else if (key > root->key) root->right = deleteBST(root->right, key);
    else {
        if (!root->left) { BSTNode* r = root->right; delete root; return r; }
        if (!root->right) { BSTNode* l = root->left; delete root; return l; }
        BSTNode* succ = root->right;
        while (succ->left) succ = succ->left;
        root->key = succ->key;
        root->right = deleteBST(root->right, succ->key);
    }
    return root;
}

// -------------------- PART 3 & 4: Graph + Min-Heap + Dijkstra --------------------
const int V = 7;
string locations[V] = {
    "University of Haripur",     // 0 (Destination)
    "DHQ Hospital Haripur",      // 1
    "Main Bazar Haripur",        // 2
    "Haripur Railway Station",   // 3
    "pandak", // 4 (Start)
    "Ayub Park",        // 5
    " Library University of 3Haripur"  // 6
};

struct Edge {
    int to;
    double weight;
    Edge* next;
    Edge(int t, double w) : to(t), weight(w), next(nullptr) {}
};

Edge* adj[V];

void addEdge(int u, int v, double w) {
    Edge* e1 = new Edge(v, w); e1->next = adj[u]; adj[u] = e1;
    Edge* e2 = new Edge(u, w); e2->next = adj[v]; adj[v] = e2;
}

struct HeapItem {
    double dist;
    int vertex;
};

class MinHeap {
private:
    HeapItem arr[100];
    int size;
public:
    MinHeap() : size(0) {}
    bool isEmpty() { return size == 0; }

    bool lessThan(HeapItem a, HeapItem b) {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex;
    }

    void insert(double dist, int vertex) {
        int i = size++;
        arr[i] = {dist, vertex};
        while (i > 0) {
            int p = (i - 1) / 2;
            if (lessThan(arr[i], arr[p])) {
                HeapItem tmp = arr[i]; arr[i] = arr[p]; arr[p] = tmp;
                i = p;
            } else break;
        }
    }

    HeapItem extractMin() {
        HeapItem root = arr[0];
        arr[0] = arr[--size];
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            if (l < size && lessThan(arr[l], arr[smallest])) smallest = l;
            if (r < size && lessThan(arr[r], arr[smallest])) smallest = r;
            if (smallest != i) {
                HeapItem tmp = arr[i]; arr[i] = arr[smallest]; arr[smallest] = tmp;
                i = smallest;
            } else break;
        }
        return root;
    }

    void display() {
        cout << "    Heap Array: [ ";
        for (int i = 0; i < size; i++) {
            cout << "(d=" << arr[i].dist << ", v=" << arr[i].vertex << ") ";
        }
        cout << "]" << endl;
    }
};

void runDijkstra(int start, int dest) {
    double dist[V];
    int pred[V];
    for (int i = 0; i < V; i++) { dist[i] = 1e9; pred[i] = -1; }
    dist[start] = 0;
    MinHeap pq;
    int opCount = 0;

    pq.insert(0, start);
    if (++opCount <= 5) { cout << "  Op " << opCount << ": insert(0, " << start << ")" << endl; pq.display(); }

    while (!pq.isEmpty()) {
        HeapItem cur = pq.extractMin();
        if (++opCount <= 5) { cout << "  Op " << opCount << ": extractMin() -> (d=" << cur.dist << ", v=" << cur.vertex << ")" << endl; pq.display(); }
        if (cur.dist > dist[cur.vertex]) continue;

        Edge* e = adj[cur.vertex];
        while (e) {
            if (dist[cur.vertex] + e->weight < dist[e->to]) {
                dist[e->to] = dist[cur.vertex] + e->weight;
                pred[e->to] = cur.vertex;
                pq.insert(dist[e->to], e->to);
                if (++opCount <= 5) { cout << "  Op " << opCount << ": insert(" << dist[e->to] << ", " << e->to << ")" << endl; pq.display(); }
            }
            e = e->next;
        }
    }

    cout << "Shortest Distances from " << start << " (" << locations[start] << "):" << endl;
    for (int i = 0; i < V; i++) {
        cout << "    To " << i << " (" << locations[i] << "): " << dist[i] << " km" << endl;
    }
    cout << " Shortest Path to Destination " << dest << " (" << locations[dest] << "): ";
    int path[V], plen = 0, curr = dest;
    while (curr != -1) { path[plen++] = curr; curr = pred[curr]; }
    for (int i = plen - 1; i >= 0; i--) {
        cout << locations[path[i]] << (i > 0 ? " -> " : "");
    }
    cout << " (Total: " << dist[dest] << " km)" << endl;
}

// -------------------- PART 5: Topological Sort (Kahn's Algorithm) --------------------
const int COURSES = 6;
string courseNames[COURSES] = {
    "Programming Fundamentals",
    "Object-Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

void kahnTopoSort(int mat[COURSES][COURSES]) {
    int indeg[COURSES] = {0};
    for (int j = 0; j < COURSES; j++)
        for (int i = 0; i < COURSES; i++)
            if (mat[i][j]) indeg[j]++;

    int q[20], qFront = 0, qRear = 0;
    for (int i = 0; i < COURSES; i++) if (indeg[i] == 0) q[qRear++] = i;

    int processed = 0, order[COURSES];
    while (qFront < qRear) {
        int u = q[qFront++];
        order[processed++] = u;
        for (int v = 0; v < COURSES; v++) {
            if (mat[u][v]) {
                indeg[v]--;
                if (indeg[v] == 0) q[qRear++] = v;
            }
        }
    }

    if (processed < COURSES) {
        cout << "  CYCLE DETECTED! Valid topological ordering does NOT exist (processed "
             << processed << "/" << COURSES << ")." << endl;
    } else {
        cout << "  Valid Topological Ordering:" << endl;
        for (int i = 0; i < COURSES; i++) {
            cout << "    " << (i + 1) << ". " << courseNames[order[i]] << endl;
        }
    }
}

int main() {
    displayBanner();

    string places[10] = {
        "Home of Umer Hafeez Ghori", "University of Haripur", "DHQ Hospital Haripur",
        "Main Bazar Haripur", "Haripur Railway Station", "pandak",
        "Ayub Park", " Library university Haripur", "Haripur Sports Complex",
        "Government High School No 1"
    };

    for (int i = 0; i < V; i++) adj[i] = nullptr;
    addEdge(0, 1, 3.8); addEdge(0, 4, 4.5); addEdge(1, 2, 1.5);
    addEdge(1, 6, 1.2); addEdge(2, 3, 2.0); addEdge(2, 4, 1.8);
    addEdge(2, 5, 1.6); addEdge(3, 4, 2.2); addEdge(4, 5, 2.5);
    addEdge(5, 6, 2.1);

    int choice;
    do {
        cout << "===== HARIPUR INFORMATION & NAVIGATION MENU =====" << endl;
        cout << "1. Part 1: Hash Tables (Chaining & Linear Probing)" << endl;
        cout << "2. Part 2: Binary Search Tree (BST)" << endl;
        cout << "3. Part 3: Graph Adjacency List" << endl;
        cout << "4. Part 4: Dijkstra's Algorithm with Min-Heap" << endl;
        cout << "5. Part 5: Topological Sort & Cycle Detection" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            ChainingHashTable cht;
            LinearProbingHashTable lpht;
            cout << "--- Inserting 10 Keys into Chaining Hash Table ---" << endl;
            for (int i = 0; i < 10; i++) cht.insert(places[i]);
            cht.display();
            cout << "Search 'University of Haripur': " << (cht.search("University of Haripur") ? "FOUND" : "NOT FOUND") << endl;
            cout << "Search 'Islamabad Airport': " << (cht.search("Islamabad Airport") ? "FOUND" : "NOT FOUND") << endl;
            cht.remove("Ayub Park");
            cout << "After deleting 'Ayub Park':" << endl;
            cht.display();

            cout << "--- Inserting 10 Keys into Linear Probing Hash Table ---" << endl;
            for (int i = 0; i < 10; i++) lpht.insert(places[i]);
            lpht.display();
        } else if (choice == 2) {
            int keys[10] = {4, 17, 30, 43, 56, 69, 82, 95, 8, 21};
            BSTNode* root = nullptr;
            cout << "Generated BST Keys: ";
            for (int i = 0; i < 10; i++) { cout << keys[i] << " "; root = insertBST(root, keys[i]); }
            cout << "Inorder: "; inorder(root);
            cout << "Preorder: "; preorder(root);
            cout << "Postorder: "; postorder(root);
            cout << "Height: " << treeHeight(root) << " | Min: " << findMin(root) << " | Max: " << findMax(root) << endl;
            cout << "Search key_5 (69): " << (searchBST(root, 69) ? "FOUND" : "NOT FOUND") << endl;
            root = deleteBST(root, 4);
            cout << "Inorder after deleting root (4): "; inorder(root); cout << endl;
        } else if (choice == 3) {
            cout << "--- Graph Adjacency List (Haripur Locations) ---" << endl;
            for (int i = 0; i < V; i++) {
                cout << i << " (" << locations[i] << "): ";
                Edge* e = adj[i];
                while (e) { cout << "-> [" << e->to << ", " << e->weight << "km] "; e = e->next; }
                cout << endl;
            }
        } else if (choice == 4) {
            cout << "--- Dijkstra's Algorithm (Start=4, Dest=0) ---" << endl;
            runDijkstra(4, 0);
        } else if (choice == 5) {
            int mat[COURSES][COURSES] = {0};
            mat[0][1] = 1; mat[1][2] = 1; mat[2][3] = 1;
            mat[2][4] = 1; mat[3][5] = 1; mat[4][5] = 1;
            cout << "--- Initial DAG Topological Sort ---" << endl;
            kahnTopoSort(mat);
            cout << "--- After Adding Reverse Edge (Algorithms -> Data Structures) ---" << endl;
            mat[3][2] = 1;
            kahnTopoSort(mat);
        }
    } while (choice != 0);

    return 0;
}
