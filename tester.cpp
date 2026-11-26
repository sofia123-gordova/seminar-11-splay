#include "splay.cpp"
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

void measure(Node* (*insert_func)(Node*, int),
             const vector<int>& data) {
    Node* root = nullptr;

    Node::rotations = 0;
    Node::splaySteps = 0;

    auto start = chrono::high_resolution_clock::now();

    for (int key : data) {
        root = insert_func(root, key);
    }

    auto finish = chrono::high_resolution_clock::now();

    double time = chrono::duration<double, milli>(
        finish - start).count();

    printStats(root);
    cout << "Time: " << time << " ms" << endl;

    clearTree(root);
}

int main() {
    srand(42);

    Node* root = nullptr;

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);

    cout << "Operation test" << endl;
    cout << "Root after insert: " << root->key << endl;

    root = find(root, 10);
    cout << "Root after find(10): " << root->key << endl;

    root = remove(root, 20);
    root = find(root, 20);

    if (root == nullptr || root->key != 20)
        cout << "20 successfully removed" << endl;
    else
        cout << "Remove error" << endl;

    clearTree(root);

    vector<int> randomData;
    vector<int> sortedData;
    vector<int> hotspotData;
    vector<int> minMaxData;

    for (int i = 0; i < 10000; i++) {
        randomData.push_back(rand() % 100000);
        sortedData.push_back(i + 1);

        if (i < 5000)
            hotspotData.push_back(42);
        else
            hotspotData.push_back(rand() % 100000);

        if (i % 2 == 0)
            minMaxData.push_back(i / 2 + 1);
        else
            minMaxData.push_back(10000 - i / 2);
    }

    cout << "\nRandom:" << endl;
    measure(insert, randomData);

    cout << "\nSorted:" << endl;
    measure(insert, sortedData);

    cout << "\nHotspot:" << endl;
    measure(insert, hotspotData);

    cout << "\nMin/Max:" << endl;
    measure(insert, minMaxData);

    return 0;
}