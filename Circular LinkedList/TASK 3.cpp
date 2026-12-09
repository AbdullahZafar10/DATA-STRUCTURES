#include <iostream>
using namespace std;

struct Node {
    int roll;
    string name;
    float marks;
    Node* next;
};

void insertBeginning(Node*& head, int r, string n, float m) {
    Node* newNode = new Node{ r, n, m, head };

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

void insertEnd(Node*& head, int r, string n, float m) {
    Node* newNode = new Node{ r, n, m, head };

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

void insertAfter(Node* head, int roll, int r, string n, float m) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == roll) {
            Node* newNode = new Node{ r, n, m, temp->next };
            temp->next = newNode;
            cout << "Student inserted!\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Roll number not found!\n";
}

void deleteStudent(Node*& head, int roll) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do {
        if (temp->roll == roll) {
            if (temp == head && temp->next == head) {
                delete temp;
                head = NULL;
                cout << "Student deleted!\n";
                return;
            }

            if (temp == head) {
                Node* last = head;

                while (last->next != head)
                    last = last->next;

                head = head->next;
                last->next = head;
            }
            else {
                prev->next = temp->next;
            }

            delete temp;
            cout << "Student deleted!\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void display(Node* head) {
    if (head == NULL) {
        cout << "No student records!\n";
        return;
    }

    Node* temp = head;

    cout << "\nRoll No\tName\tMarks\n";
    cout << "-------------------------\n";

    do {
        cout << temp->roll << "\t"
            << temp->name << "\t"
            << temp->marks << endl;

        temp = temp->next;

    } while (temp != head);
}

void search(Node* head, int roll) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == roll) {
            cout << "Roll No: " << temp->roll << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Marks: " << temp->marks << endl;
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void update(Node* head, int roll) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->roll == roll) {
            cout << "Enter new name: ";
            cin >> temp->name;

            cout << "Enter new marks: ";
            cin >> temp->marks;

            cout << "Record updated!\n";
            return;
        }

        temp = temp->next;

    } while (temp != head);

    cout << "Student not found!\n";
}

void statistics(Node* head) {
    if (head == NULL) {
        cout << "No records available!\n";
        return;
    }

    Node* temp = head;

    float highest = head->marks;
    float lowest = head->marks;
    float total = 0;
    int count = 0;

    do {
        if (temp->marks > highest)
            highest = temp->marks;

        if (temp->marks < lowest)
            lowest = temp->marks;

        total += temp->marks;
        count++;

        temp = temp->next;

    } while (temp != head);

    cout << "Highest Marks: " << highest << endl;
    cout << "Lowest Marks: " << lowest << endl;
    cout << "Average Marks: " << total / count << endl;
}

int main() {
    Node* head = NULL;

    int choice, roll, r;
    string name;
    float marks;

    do {
        cout << "\n===== STUDENT RECORD SYSTEM =====";
        cout << "\n1. Insert at Beginning";
        cout << "\n2. Insert at End";
        cout << "\n3. Insert After Roll Number";
        cout << "\n4. Delete Student";
        cout << "\n5. Display Students";
        cout << "\n6. Search Student";
        cout << "\n7. Update Student";
        cout << "\n8. Calculate Statistics";
        cout << "\n9. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Roll, Name and Marks: ";
            cin >> r >> name >> marks;
            insertBeginning(head, r, name, marks);
            break;

        case 2:
            cout << "Enter Roll, Name and Marks: ";
            cin >> r >> name >> marks;
            insertEnd(head, r, name, marks);
            break;

        case 3:
            cout << "Enter existing Roll Number: ";
            cin >> roll;

            cout << "Enter new Roll, Name and Marks: ";
            cin >> r >> name >> marks;

            insertAfter(head, roll, r, name, marks);
            break;

        case 4:
            cout << "Enter Roll Number to delete: ";
            cin >> roll;
            deleteStudent(head, roll);
            break;

        case 5:
            display(head);
            break;

        case 6:
            cout << "Enter Roll Number to search: ";
            cin >> roll;
            search(head, roll);
            break;

        case 7:
            cout << "Enter Roll Number to update: ";
            cin >> roll;
            update(head, roll);
            break;

        case 8:
            statistics(head);
            break;

        case 9:
            cout << "Program ended!";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 9);

    return 0;
}
