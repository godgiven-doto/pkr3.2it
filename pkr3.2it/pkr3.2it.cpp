#include <iostream>

struct Node {
    int data;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void printList(const Node* head) {
    if (head == nullptr) {
        std::cout << "The list is empty." << std::endl;
        return;
    }
    const Node* current = head;
    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }
    std::cout << "nullptr" << std::endl;
}

void removeElementsAfterValue(Node* head, int targetValue) {
    if (head == nullptr) {
        return;
    }

    Node* current = head;

    while (current != nullptr) {
        if (current->data == targetValue && current->next != nullptr) {
            Node* nodeToDelete = current->next;     
            current->next = nodeToDelete->next;     
            delete nodeToDelete;                   

        }

        current = current->next;
    }
}

void clearList(Node*& head) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

int main() {
    Node* listHead = nullptr;

    int initialData[] = { 10, 5, 20, 30, 5, 40, 50, 5 };
    int n = sizeof(initialData) / sizeof(initialData[0]);

    for (int i = 0; i < n; ++i) {
        appendNode(listHead, initialData[i]);
    }

    std::cout << "--- Initial List State ---" << std::endl;
    printList(listHead);
    std::cout << "--------------------------" << std::endl;

    int target;
    std::cout << "\nEnter the target value AFTER which elements should be deleted: ";
    std::cin >> target;

    removeElementsAfterValue(listHead, target);

    std::cout << "\n--- Result After Operation ---" << std::endl;
    printList(listHead);
    std::cout << "------------------------------" << std::endl;

    clearList(listHead);

    return 0;
}