#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include "bptree/bptree.hpp"

using namespace std;
using namespace bptree;

#define _CRT_SECURE_NO_DEPRECATE  // for VS 2019

void insertionMethod(BPTree** bPTree) {
    int rollNo;
    int age, marks;
    string name;

    cout << "Please provide the rollNo: ";
    cin >> rollNo;

    cout << "\nWhat's the Name, Age and Marks acquired?: ";
    cin >> name >> age >> marks;

    string fileName = "DBFiles/" + to_string(rollNo) + ".txt";

    FILE* filePtr = fopen(fileName.c_str(), "w");

    if (filePtr == NULL) {
        cout << "Error: Could not create file " << fileName << endl;
        return;
    }

    string userTuple =
        name + " " + to_string(age) + " " + to_string(marks) + "\n";

    fprintf(filePtr, "%s", userTuple.c_str());

    (*bPTree)->insert(rollNo, filePtr);

    fclose(filePtr);

    cout << "Insertion of roll No: "
         << rollNo << " Successful" << endl;
}

void searchMethod(BPTree* bPTree) {
    int rollNo;

    cout << "What's the RollNo to Search? ";
    cin >> rollNo;

    bPTree->search(rollNo);
}

void rangeSearchMethod(BPTree* bPTree) {
    int lowerKey, upperKey;

    cout << "Enter lower key: ";
    cin >> lowerKey;

    cout << "Enter upper key: ";
    cin >> upperKey;

    cout << "\nRecords in range ["
         << lowerKey << ", " << upperKey << "]:" << endl;

    bPTree->rangeSearch(lowerKey, upperKey);
}

void printMethod(BPTree* bPTree) {
    int opt;

    cout << "Press\n"
         << "\t1. Hierarchical Display\n"
         << "\t2. Sequential Display\n";

    cin >> opt;

    cout << "\nHere is your File Structure" << endl;

    if (opt == 1) {
        bPTree->display(bPTree->getRoot());
    } else if (opt == 2) {
        bPTree->seqDisplay(bPTree->getRoot());
    } else {
        cout << "Invalid display option!" << endl;
    }
}

void deleteMethod(BPTree* bPTree) {
    cout << "Showing you the Tree, Choose a key from here: "
         << endl;

    bPTree->display(bPTree->getRoot());

    int tmp;

    cout << "Enter a key to delete: ";
    cin >> tmp;

    bPTree->removeKey(tmp);

    cout << "\nUpdated Tree:" << endl;
    bPTree->display(bPTree->getRoot());
}

int main() {
    cout << "\n*** Welcome to DATABASE SERVER ***\n"
         << endl;

    bool flag = true;
    int option;

    int maxChildInt = 4;
    int maxNodeLeaf = 3;

    cout << "Please provide the value to limit maximum "
         << "child Internal Nodes can have: ";
    cin >> maxChildInt;

    cout << "\nAnd now limit the maximum number of "
         << "keys Leaf Nodes can have: ";
    cin >> maxNodeLeaf;

    BPTree* bPTree = new BPTree(maxChildInt, maxNodeLeaf);

    do {
        cout << "\nPlease provide the queries with respective keys:"
             << endl;

        cout << "\n\tPress 1: Insertion"
             << "\n\tPress 2: Search"
             << "\n\tPress 3: Print Tree"
             << "\n\tPress 4: Delete Key In Tree"
             << "\n\tPress 5: Range Search"
             << "\n\tPress 6: Exit"
             << endl;

        cout << "\nEnter option: ";
        cin >> option;

        switch (option) {

            case 1:
                insertionMethod(&bPTree);
                break;

            case 2:
                searchMethod(bPTree);
                break;

            case 3:
                printMethod(bPTree);
                break;

            case 4:
                deleteMethod(bPTree);
                break;

            case 5:
                rangeSearchMethod(bPTree);
                break;

            case 6:
                flag = false;
                cout << "\nExiting database server..." << endl;
                break;

            default:
                cout << "\nInvalid option! Please try again."
                     << endl;
                break;
        }

    } while (flag);

    delete bPTree;

    return 0;
}
