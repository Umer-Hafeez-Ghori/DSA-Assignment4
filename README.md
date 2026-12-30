# DSA-Assignment-4-F24-0904

**University:** University of Haripur (Department of Information Technology)  
**Course:** Data Structures and Algorithms (Post-Midterm Assignment 4)  
**Student Name:** Umer Hafeez Ghori  
**Roll Number:** F24-0904  
**Section:** Section C (BS Computer Science)  
**Personalized Parameters:** `RR = 04`, `T = 0`, `U = 4`  
**Project:** Haripur Information & Navigation System

## Project Description
A C++ application demonstrating hashing, binary search trees, graph traversals, shortest-path routing, and topological sorting/cycle detection without using built-in STL containers. Every run displays the mandatory identification banner with the system clock's date and time.

### Personalized Parameters
- Hash Table Size (`m`): `11 + (04 mod 5) = 15`
- Hash Function: `h(key) = (ASCII Sum(key) + 4) mod 15`
- BST Keys (`i = 0..9`): `4, 17, 30, 43, 56, 69, 82, 95, 8, 21`
- Graph Start Vertex: `4` (General Bus Stand Haripur)
- Graph Destination Vertex: `0` (University of Haripur)

## Implemented Data Structures & Algorithms
- Hash Tables (Custom): Separate Chaining and Linear Probing (`insert`, `search`, `remove`/`delete`, `display`, load factor, and collision tracking)
- Binary Search Tree (BST): Insertion, search, inorder/preorder/postorder traversals, height calculation, min/max lookup, and root deletion using inorder successor
- Graph & Traversals: Adjacency list of 7 Haripur locations with bidirectional road weights
- Shortest Path: Array-based Binary Min-Heap (`insert`, `extractMin`, `display`) with lazy-insertion Dijkstra's algorithm and path reconstruction
- Topological Sort & Cycle Detection: Kahn's algorithm using a custom array queue, plus reverse-edge cycle detection

## Compilation & Execution
```bash
g++ -std=c++17 Source_Code/Assignment4.cpp -o Assignment4
./Assignment4