#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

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

namespace NativeUnitTestProject
{
    TEST_CLASS(ListOperationsTests)
    {
    public:

        TEST_METHOD(TestAppendToEmptyList)
        {
            Node* head = nullptr;
            appendNode(head, 42);

            Assert::IsNotNull(head);
            Assert::AreEqual(42, head->data);
            Assert::IsNull(head->next);

            clearList(head);
        }

        TEST_METHOD(TestRemoveElementAfterValue_Success)
        {
            Node* head = nullptr;
            appendNode(head, 10);
            appendNode(head, 5);
            appendNode(head, 20);
            appendNode(head, 30);

            removeElementsAfterValue(head, 5);

            Assert::AreEqual(10, head->data);
            Assert::AreEqual(5, head->next->data);
            Assert::AreEqual(30, head->next->next->data);
            Assert::IsNull(head->next->next->next);

            clearList(head);
        }

        TEST_METHOD(TestRemoveElementAfterValue_TargetIsLast)
        {
            Node* head = nullptr;
            appendNode(head, 10);
            appendNode(head, 5);

            removeElementsAfterValue(head, 5);

            Assert::AreEqual(10, head->data);
            Assert::AreEqual(5, head->next->data);
            Assert::IsNull(head->next->next);

            clearList(head);
        }

        TEST_METHOD(TestRemoveElementAfterValue_EmptyList)
        {
            Node* head = nullptr;

            removeElementsAfterValue(head, 5);

            Assert::IsNull(head);
        }
    };
}