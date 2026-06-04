#ifndef ARRAYBASEDLIST_H
#define ARRAYBASEDLIST_H

// Include the NodePool header for node management
#include "nodePool.h"

#include <iostream>
using namespace std;

template <typename ElementType>
class ArrayBasedList {
public:
    // Default constructor
    ArrayBasedList();

    //copy constructor
    ArrayBasedList(const ArrayBasedList &orig);

    // Destructor
    ~ArrayBasedList();

    // Checks if the list is empty
    bool isEmpty() const;

    // Checks if the list is full
    bool isFull() const;

    // Inserts an element at the specified index
    void insertAt(int index, const ElementType &value);

    // Deletes the value at the specified index
    void deleteAt(int index);

    // Searches for a value and returns its index, or -1 if not found
    int search(const ElementType &value) const;

    // Displays the list contents
    void display(ostream &out) const;

    // Assignment operator
    ArrayBasedList &operator=(const ArrayBasedList &orig);

    //getter for nodePool

    const NodePool<ElementType>& getNodePool() const {
        return nodePool;
    }

private:
    int myFirst; // Index of the first node in the list
    NodePool<ElementType> nodePool; // Node pool for managing nodes
    void clear(); // Helper function to clear the list

};

// ---------------------------IMPLEMENTATION-------------------------- //


// Constructor
template <typename ElementType>
ArrayBasedList<ElementType>::ArrayBasedList() {
    myFirst = NULL_VALUE; // Initialize the list as empty
}


// Copy Constructor

template <typename ElementType>
ArrayBasedList<ElementType>::ArrayBasedList(const ArrayBasedList &orig) {
    // If original list is empty, initialize as empty
    if (orig.myFirst == NULL_VALUE) {
        return;
    }

    // Traverse the original list and copy each element

    int otherPtr = orig.myFirst;
    int position = 0;
    while (otherPtr != NULL_VALUE) {
        // Copy data from original list to new list
        insertAt(position, orig.nodePool[otherPtr].data);
        otherPtr = nodePool[otherPtr].next; // Move to the next node in original list
        position++; // Increment position for new list
    }
}
// Clears the entire list by returning all nodes to the pool

template <typename ElementType>
void ArrayBasedList<ElementType>::clear() {
    int current = myFirst;
    // Traverse the list and delete each node
    while (current != NULL_VALUE) {
        int next = nodePool[current].next; // Save next pointer before deletion
        nodePool.deleteNode(current); // Return node to pool
        current = next; // Move to next node

    }
    myFirst = NULL_VALUE; // Mark list as empty

}

// Destructor - clears the list if not empty

template <typename ElementType>
ArrayBasedList<ElementType>::~ArrayBasedList() {
    if (!isEmpty()) {
        clear();
    }
}

// Checks if the list contains no elements

template <typename ElementType>
bool ArrayBasedList<ElementType>::isEmpty() const {
    return myFirst == NULL_VALUE; // True if first pointer is null
}

//Checks if the list is full (no more nodes available in pool)

template <typename ElementType>
bool ArrayBasedList<ElementType>::isFull() const {
    return nodePool.countAvailableNodes() == 0; // True if no free nodes
}

// Inserts a value at the specified position in the list

template <typename ElementType>
void ArrayBasedList<ElementType>::insertAt(int index, const ElementType &value) {
    // Validate index range
    if (index < 0 || index >= CAPACITY) {
        cerr << "Invalid index";
        exit(1);
    }

    // Allocate a new node from the pool
    int newNodeIndex = nodePool.newNode();
    if (newNodeIndex == NULL_VALUE) {
        cerr << "List is full";
        exit(1);
    }

    // Initialize the new node with the given value
    nodePool[newNodeIndex] = typename NodePool<ElementType>::Node(value);

    // Handle insertion at the beginning of the list
    if (index == 0) {
        nodePool[newNodeIndex].next = myFirst; // New node points to old first
        myFirst = newNodeIndex; // Update first pointer to new node
    } else {
        // Find the node before the insertion point
        int prev = myFirst;
        for (int i = 0; i < index - 1; i++) {
            if (prev == NULL_VALUE) {
                // Index out of bounds - clean up and exit
                nodePool.deleteNode(newNodeIndex);
                cerr << "Index out of bounds";
                exit(1);
            }
            prev = nodePool[prev].next; // Move to next node
        }
        // Insert the new node between prev and prev->next
        nodePool[newNodeIndex].next = nodePool[prev].next;
        nodePool[prev].next = newNodeIndex;
    }
}

// Deletes the node at the specified position

template <typename ElementType>
void ArrayBasedList<ElementType>::deleteAt(int index) {
    // Validate index and check if list is empty
    if (index < 0 || isEmpty()) {
        cerr << "Invalid index or list is empty";
        exit(1);
    }

    // Handle deletion of first node
    int toDelete;

    if (index == 0) {
        toDelete = myFirst; // Node to delete is the first node
        myFirst = nodePool[myFirst].next; // Update first pointer
    } else {
        // Find the node before the one to delete
        int prev = myFirst;
        for (int i = 0; i < index - 1; i++) {
            if (prev == NULL_VALUE) {
                cerr << "Index out of bounds";
                exit(1);
            }
            prev = nodePool[prev].next; // Move to next node
        }
        toDelete = nodePool[prev].next; // Node to delete is after prev
        if (toDelete == NULL_VALUE) {
            cerr << "Index out of bounds";
            exit(1);
        }
        // Bypass the node to be deleted
        nodePool[prev].next = nodePool[toDelete].next;
    }
    // Return the deleted node to the pool
    nodePool.deleteNode(toDelete);
}

// Searches for a value in the list and returns its position

template <typename ElementType>
int ArrayBasedList<ElementType>::search(const ElementType &value) const {
    int current = myFirst; // Start at first node
    int index = 0; // Position counter

    // Traverse the list
    while (current != NULL_VALUE) {
        // Check if current node contains the value
        if (nodePool[current].data == value) {
            return index; // Return position if found

        }
        current = nodePool[current].next; // Move to next node
        index++; // Increment position counter
    }
    return -1; // Value not found

}

// Displays the list contents to an output stream

template <typename ElementType>
void ArrayBasedList<ElementType>::display(ostream &out) const {
    int current = myFirst;
    // Check if list is empty
    if (current == NULL_VALUE) {
        out << "List is empty." << endl;
    } else {
        // Traverse and print each element
        while (current != NULL_VALUE) {
            out << nodePool[current].data << " "; // Print data
            current = nodePool[current].next; // Move to next node
        }
        out << endl; // New line after printing all elements
    }
}

// Assignment operator- preforms deep copy

template <typename ElementType>
ArrayBasedList<ElementType> &ArrayBasedList<ElementType>::operator=(const ArrayBasedList &orig) {
    // Check for self-assignment
    if (this != &orig) {
        // Clear current list contents
        clear();
        // If original list is empty, return empty list
        if (orig.myFirst == NULL_VALUE) {
            return *this;
        }

        // Copy each element from original list
        int otherPtr = orig.myFirst; // Pointer to original list
        int position = 0; // Position counter
        while (otherPtr != NULL_VALUE) {
            insertAt(position, orig.nodePool[otherPtr].data); // Copy element
            otherPtr = nodePool[otherPtr].next; // Move to next in original
            position++; // Increment position
        }
    }
    return *this; // Return reference for chaining
}

#endif