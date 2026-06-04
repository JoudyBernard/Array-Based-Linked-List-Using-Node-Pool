#include <iostream>
#include "ArrayBasedList.h"
using namespace std;

/*
 * ----------------------------------------------------------
 *  PROGRAM: Array-Based List Tester
 *  PURPOSE:
 *      Provides a menu-driven interface to test the
 *      ArrayBasedList class, which internally uses a NodePool.
 *
 *  FEATURES:
 *      - Insert a value at a given index
 *      - Delete a value at a given index
 *      - Search for a specific value
 *      - Display list contents and internal node-pool status
 *      - Show node pool free/used counts and node table
 * ----------------------------------------------------------
 */

// ==== FUNCTION PROTOTYPES ====
// Shows the menu options to the user.
void printMenu();

// Prints the current list and all internal NodePool info.
void showStatus(const ArrayBasedList<int>& list);


// ==== MAIN ====
// Allows the user to manipulate the ArrayBasedList. 
// Loops until user exits.

int main() {
    ArrayBasedList<int> list; // Main list instance

    int choice, index, value;

    do {
        printMenu();
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                // INSERT OPERATION
                cout << "Index to insert at: ";
                cin >> index;
                cout << "Value: ";
                cin >> value;
                list.insertAt(index, value);
                cout << "\n Inserted " << value << " at index " << index << endl;
                showStatus(list);
                break;

            case 2:
                // DELETE OPERATION
                cout << "Index to delete: ";
                cin >> index;
                list.deleteAt(index);
                cout << "\n Deleted at index " << index << endl;
                showStatus(list);
                break;

            case 3:
                // SEARCH OPERATION
                cout << "Value to search: ";
                cin >> value;
                index = list.search(value);
                if (index == -1)
                    cout << value << " not found.\n";
                else
                    cout << value << " found at index " << index << endl;

                showStatus(list);
                break;

            case 4:
                // DISPLAY LIST
                cout << "\nCurrent list: ";
                list.display(cout);
                showStatus(list);
                break;

            case 5:
                // EXIT OPTION
                cout << "Exiting...\n";
                break;

            default:
                // INVALID INPUT HANDLING
                cout << "Invalid choice.\n";
                break;
        }

    } while (choice != 5); // stop when user picks Exit

    return 0;
}


// ====================================
// MENU PRINT
// Prints the main menu options.
// ====================================

void printMenu() {
    cout << "\n=========== ARRAY-BASED LIST MENU ===========\n";
    cout << "1. Insert at index\n";
    cout << "2. Delete at index\n";
    cout << "3. Search for value\n";
    cout << "4. Display list and pool status\n";
    cout << "5. Exit\n";
    cout << "=============================================\n";
}


// =====================================================
// STATUS DISPLAY
//
// Displays internal details of the current list:
//   • List contents
//   • NodePool statistics
//   • Free list head (freePtr)
//   • Full node pool table (index, data, next, free?)
//
// =====================================================

void showStatus(const ArrayBasedList<int>& list) {
    const NodePool<int>& pool = list.getNodePool();

    cout << "\n--------- LIST STATUS ---------\n";
    cout << "List contents: ";
    list.display(cout);

    cout << "Available free nodes: " << pool.countAvailableNodes() << endl;
    cout << "Used nodes: " << pool.countUsedNodes() << endl;

    //Search for the first free node
    int freePtr = -1;
    for (int i = 0; i < CAPACITY; i++)
        if (pool.isNodeFree(i)) {
            freePtr = i;
            break;
        }

    cout << "Free list head (freePtr): " << freePtr << endl;

    cout << "\n--- Node Pool Table ---\n";
    cout << "Idx | Data | Next | Free?\n";
    cout << "----------------------------\n";

    // Print each pool entry: data, next pointer and free status
    for (int i = 0; i < CAPACITY; i++) {
        bool isFree = pool.isNodeFree(i);
        cout << " " << i
                << "   |  " << pool[i].data
                << "   |  " << pool[i].next
                << "   |  " << (isFree ? "YES" : "NO")
                << endl;
    }

    cout << "--------------------------------\n";
}
