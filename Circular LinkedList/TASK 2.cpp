#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};
void deleteFromBeginning(Node*& head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;
    Node* last = head;

    while (last->next != head)
        last = last->next;

    head = head->next;
    last->next = head;
    delete temp;
}
void deleteFromEnd(Node*& head) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }
    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;

    while (temp->next->next != head)
        temp = temp->next;

    delete temp->next;
    temp->next = head;
}
void deleteFromPosition(Node*& head, int pos) {
    if (head == NULL || pos < 1) {
        cout << "Invalid position!\n";
        return;
    }

    if (pos == 1) {
        deleteFromBeginning(head);
        return;
    }

    Node* temp = head;

    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;

        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    if (temp->next == head) {
        cout << "Invalid position!\n";
        return;
    }

    Node* del = temp->next;
    temp->next = del->next;
    delete del;
}
void search(Node* head, int value) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    int pos = 1;

    do {
        if (temp->data == value) {
            cout << "Found at position: " << pos << endl;
            return;
        }

        temp = temp->next;
        pos++;

    } while (temp != head);

    cout << "Element not found!\n";
}
void update(Node* head, int pos, int newValue) {
    if (head == NULL || pos < 1) {
        cout << "Invalid position!\n";
        return;
    }

    Node* temp = head;

    for (int i = 1; i < pos; i++) {
        temp = temp->next;

        if (temp == head) {
            cout << "Invalid position!\n";
            return;
        }
    }

    temp->data = newValue;
    cout << "Value updated!\n";
}
int countNodes(Node* head) {
    if (head == NULL)
        return 0;

    int count = 0;
    Node* temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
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
    int choice, value, pos, newValue;

    do {
        cout << "\n1. Delete from Beginning";
        cout << "\n2. Delete from End";
        cout << "\n3. Delete from Position";
        cout << "\n4. Search Element";
        cout << "\n5. Update Value";
        cout << "\n6. Count Nodes";
        cout << "\n7. Display List";
        cout << "\n8. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            deleteFromBeginning(head);
            break;

        case 2:
            deleteFromEnd(head);
            break;

        case 3:
            cout << "Enter position: ";
            cin >> pos;
            deleteFromPosition(head, pos);
            break;

        case 4:
            cout << "Enter value to search: ";
            cin >> value;
            search(head, value);
            break;

        case 5:
            cout << "Enter position and new value: ";
            cin >> pos >> newValue;
            update(head, pos, newValue);
            break;

        case 6:
            cout << "Total nodes: " << countNodes(head) << endl;
            break;

        case 7:
            display(head);
            break;

        case 8:
            cout << "Program ended!";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 8);

    return 0;
}
