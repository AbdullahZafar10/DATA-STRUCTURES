#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertAtBeginning(Node*& head, int value) {
    Node* newNode = new Node{ value, NULL };

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

void insertAtEnd(Node*& head, int value) {
    Node* newNode = new Node{ value, head };

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
}
void insertAtPosition(Node*& head, int value, int pos) {
    if (pos == 1) {
        insertAtBeginning(head, value);
        return;
    }

    Node* temp = head;

    if (temp == NULL) {
        cout << "Invalid position!\n";
        return;
    }

    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    Node* newNode = new Node{ value, temp->next };
    temp->next = newNode;
}
void display(Node* head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);

    cout << endl;
}
int main() {
    Node* head = NULL;
    int choice, value, pos;

    do {
        cout << "\n1. Insert at Beginning";
        cout << "\n2. Insert at End";
        cout << "\n3. Insert at Position";
        cout << "\n4. Display";
        cout << "\n5. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            insertAtBeginning(head, value);
            break;

        case 2:
            cout << "Enter value: ";
            cin >> value;
            insertAtEnd(head, value);
            break;

        case 3:
            cout << "Enter value and position: ";
            cin >> value >> pos;
            insertAtPosition(head, value, pos);
            break;

        case 4:
            display(head);
            break;

        case 5:
            cout << "Exit!";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 5);

    return 0;
}
