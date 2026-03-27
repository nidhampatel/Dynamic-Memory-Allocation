#include <iostream>
#include <string>

// Class: Node (The building block)
class Node {
public:
    int data;
    Node* next;

    // Constructor
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Base Class: Dynamic Memory Allocation Management
class LinkedList {
private:
    Node* head; // Attribute: Head

public:
    // Constructor
    LinkedList() {
        head = nullptr;
    }

    // 1. Basic Implementation: Append
    void append(int data) {
        Node* newNode = new Node(data); // Dynamic Memory Allocation
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    // 2. Insert at Beginning
    void insert_at_beginning(int data) {
        Node* newNode = new Node(data); // Attribute: New node
        newNode->next = head;           // Attribute: next node
        head = newNode;
    }

    // 3. Search Operation
    bool search(int key) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == key) return true;
            current = current->next;
        }
        return false;
    }

    // 4. Deletion of a Node
    void delete_node(int key) {
        Node* temp = head;
        Node* prev = nullptr;

        // If head node itself holds the key
        if (temp != nullptr && temp->data == key) {
            head = temp->next;
            delete temp; // Free memory
            return;
        }

        // Search for the key
        while (temp != nullptr && temp->data != key) {
            prev = temp;
            temp = temp->next;
        }

        // If key was not present
        if (temp == nullptr) return;

        // Unlink the node from linked list
        prev->next = temp->next;
        delete temp; // Free memory
    }

    // 5. Reversing the Linked List
    void reverse() {
        Node* prev = nullptr;
        Node* current = head;
        Node* nextNode = nullptr;

        while (current != nullptr) {
            nextNode = current->next; // Store next
            current->next = prev;     // Reverse actual pointer
            prev = current;           // Move pointers one position forward
            current = nextNode;
        }
        head = prev;
    }

    // Display Method
    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            std::cout << temp->data << " -> ";
            temp = temp->next;
        }
        std::cout << "NULL" << std::endl;
    }

    // Destructor to prevent memory leaks
    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};

// --- Execution ---
int main() {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.insert_at_beginning(5);

    std::cout << "Original List: ";
    list.display();

    std::cout << "Searching for 20: " << (list.search(20) ? "Found" : "Not Found") << std::endl;

    list.reverse();
    std::cout << "Reversed List: ";
    list.display();

    list.delete_node(10);
    std::cout << "After deleting 10: ";
    list.display();

    return 0;
}