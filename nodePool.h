#ifndef NODEPOOL_H
#define NODEPOOL_H

#include <iostream>
#include <stdexcept>

using namespace std;

const int NULL_VALUE = -1; // represents no node
const int CAPACITY = 10; //defines how many nodes the pool can hold

template <typename ElementType>

class NodePool {
public:

    /*
     * Node:
     * Represents a single element inside the memory pool.
     * data holds the stored value.
     * next is the index of the next node, forming a linked list.
     */
    class Node {
    public:
        ElementType data;
        int next;

        Node() : data(), next(NULL_VALUE) {
        } //default constructor

        Node(const ElementType &data, int nextIndex = NULL_VALUE)
        : data(data), next(nextIndex) {
        } //constructor with initialization
    };

    NodePool(); // default constructor
    int newNode(); // allocates a new node and returns its index
    void deleteNode(int index); // deallocates the node at the given index
    int countAvailableNodes() const; // returns the number of used nodes
    int countUsedNodes() const; // returns the number of used nodes
    bool isNodeFree(int index) const; // checks if a node at the given index is free
    Node &operator[](int index); // access node at index

private:
    Node nodePool[CAPACITY]; // array of nodes
    int freePtr; // index of the first free node
};

// ---------------------------IMPLEMENTATION-------------------------- // 



// -------------------------------------------------------------
// Constructor
// Initializes the node pool by chaining all nodes in a free list
// -------------------------------------------------------------

template <typename ElementType>
NodePool<ElementType>::NodePool() {
    for (int i = 0; i < CAPACITY - 1; i++) {
        nodePool[i].next = i + 1;
    }
    nodePool[CAPACITY - 1].next = NULL_VALUE;
    freePtr = 0;
}

// -------------------------------------------------------------
// newNode()
// Removes a node from the free list and returns its index.
// If no nodes are available, returns NULL_VALUE.
// -------------------------------------------------------------

template <typename ElementType>
int NodePool<ElementType>::newNode() {
    // if there are no nodes available return -1;
    if (freePtr == NULL_VALUE) {
        return NULL_VALUE;
    } else {
        // saving the index of the first free node;
        int index = freePtr;
        // assigning the first free node to the the next index of the newNode;
        freePtr = nodePool[index].next;
        // assigning -1 to the next of the newNode so we can track where the next free node is
        nodePool[index].next = NULL_VALUE;
        // returning the index of the newNode;
        return index;
    }
}

// Non-const subscript operator for node access with bounds checking

template <typename ElementType>
typename NodePool<ElementType>::Node &NodePool<ElementType>::operator[](int index) {

    if (index < 0 || index >= CAPACITY)
        throw std::out_of_range("NodePool::operator[]");
    return nodePool[index]; // Return reference to the node at the specified index

}

// Returns a node back to the free list

template <typename ElementType>
void NodePool<ElementType>::deleteNode(int index) {
    // Validate index range
    if (index < 0 || index >= CAPACITY) {
        throw std::out_of_range("index out of range"); // added exception for invalid index
    } else {
        // assigning the index to the free node pointer
        nodePool[index].next = freePtr;
        freePtr = index;
    }
}
// Counts the number of available nodes in the pool

template <typename ElementType>
int NodePool<ElementType>::countAvailableNodes() const {
    int count = 0;
    int current = freePtr;

    // Traverse the free list and count nodes
    while (current != NULL_VALUE) {
        current = nodePool[current].next; // Move to the next free node
        count++; // Increment the count
    }
    return count; // Return the total count of available nodes
}
// Counts the number of nodes currently in use

template <typename ElementType>
int NodePool<ElementType>::countUsedNodes() const {
    // Used nodes = total capacity - available nodes
    return CAPACITY - countAvailableNodes();
}

// Checks if a specific node index is in the free list

template <typename ElementType>
bool NodePool<ElementType>::isNodeFree(int index) const {

    // Validate index range
    if (index < 0 || index >= CAPACITY)
        throw std::out_of_range("index out of range"); // added exception for invalid index

    int current = freePtr; // start from the head of the free list

    // Traverse the free list to check if the index is present
    while (current != NULL_VALUE) {
        // found the index in the free list
        if (current == index) {
            return true;
        }
        current = nodePool[current].next; // Move to the next free node

    }
    return false; // Index not found in the free list
}

#endif
