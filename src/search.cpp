#include <iostream>
#include <algorithm>
#include <string>
#include "bptree/bptree.hpp"

using namespace std;
using namespace bptree;

void BPTree::search(int key) {
    if (root == NULL) {
        cout << "NO Tuples Inserted yet" << endl;
        return;
    }

    Node* cursor = root;

    while (cursor->isLeaf == false) {
        int idx = std::upper_bound(
            cursor->keys.begin(),
            cursor->keys.end(),
            key
        ) - cursor->keys.begin();

        cursor = cursor->ptr2TreeOrData.ptr2Tree[idx];
    }

    int idx = std::lower_bound(
        cursor->keys.begin(),
        cursor->keys.end(),
        key
    ) - cursor->keys.begin();
    if (idx == static_cast<int>(cursor->keys.size()) ||
        cursor->keys[idx] != key) {
        cout << "HUH!! Key NOT FOUND" << endl;
        return;
    }

    string fileName = "DBFiles/" + to_string(key) + ".txt";

    FILE* filePtr = fopen(fileName.c_str(), "r");

    if (filePtr == NULL) {
        cout << "Error: Could not open file " << fileName << endl;
        return;
    }

    cout << "Hurray!! Key FOUND" << endl;
    cout << "Corresponding Tuple Data is: ";

    char ch;
    while ((ch = fgetc(filePtr)) != EOF) {
        cout << ch;
    }

    fclose(filePtr);
    cout << endl;
}


void BPTree::rangeSearch(int lowerKey, int upperKey) {
    if (root == NULL) {
        cout << "NO Tuples Inserted yet" << endl;
        return;
    }

    if (lowerKey > upperKey) {
        cout << "Invalid range: lower key must be <= upper key" << endl;
        return;
    }

    Node* cursor = root;

    // Find the first leaf that may contain lowerKey.
    while (cursor->isLeaf == false) {
        int idx = std::upper_bound(
            cursor->keys.begin(),
            cursor->keys.end(),
            lowerKey
        ) - cursor->keys.begin();

        cursor = cursor->ptr2TreeOrData.ptr2Tree[idx];
    }

    bool found = false;

    // Traverse the linked leaf nodes.
    while (cursor != NULL) {
        for (size_t i = 0; i < cursor->keys.size(); ++i) {
            int key = cursor->keys[i];

            if (key > upperKey) {
                break;
            }

            if (key >= lowerKey) {
                cout << "Key: " << key << endl;

                string fileName = "DBFiles/" + to_string(key) + ".txt";
                FILE* filePtr = fopen(fileName.c_str(), "r");

                if (filePtr != NULL) {
                    cout << "Data: ";

                    char ch;
                    while ((ch = fgetc(filePtr)) != EOF) {
                        cout << ch;
                    }

                    fclose(filePtr);
                } else {
                    cout << "Error: Could not open file "
                         << fileName << endl;
                }

                found = true;
            }
        }

        // Stop once the current leaf has passed the upper bound.
        if (!cursor->keys.empty() &&
            cursor->keys.back() > upperKey) {
            break;
        }

        cursor = cursor->ptr2next;
    }

    if (!found) {
        cout << "No keys found in the specified range." << endl;
    }
}
