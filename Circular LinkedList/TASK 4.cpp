#include <iostream>
using namespace std;

struct Node {
    int processID;
    int burstTime;
    Node* next;
};
void insertProcess(Node*& head, int id, int burst) {
    Node* newNode = new Node{ id, burst, head };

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
void displayProcesses(Node* head) {
    if (head == NULL) {
        cout << "No processes available!\n";
        return;
    }

    Node* temp = head;

    cout << "\nProcess ID\tBurst Time\n";

    do {
        cout << temp->processID << "\t\t"
            << temp->burstTime << endl;

        temp = temp->next;

    } while (temp != head);
}
void executeRoundRobin(Node*& head, int quantum) {
    if (head == NULL) {
        cout << "No process available!\n";
        return;
    }

    if (quantum <= 0) {
        cout << "Invalid time quantum!\n";
        return;
    }

    Node* current = head;
    Node* prev = NULL;

    cout << "\nExecution Order:\n";

    while (head != NULL) {
        cout << "Process " << current->processID;

        if (current->burstTime > quantum) {
            current->burstTime -= quantum;
            cout << " executed for " << quantum << " units";
            cout << " | Remaining: " << current->burstTime << endl;

            prev = current;
            current = current->next;
        }
        else {
            cout << " completed in "
                << current->burstTime << " units\n";

            if (current->next == current) {
                delete current;
                head = NULL;
                current = NULL;
            }
            else {
                Node* del = current;

                if (current == head) {
                    Node* last = head;

                    while (last->next != head)
                        last = last->next;

                    head = head->next;
                    last->next = head;
                    current = head;
                }
                else {
                    prev->next = current->next;
                    current = current->next;
                }

                delete del;
            }
        }
    }

    cout << "\nAll processes completed!\n";
}
void removeProcess(Node*& head, int id) {
    if (head == NULL) {
        cout << "No processes available!\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    do {
        if (temp->processID == id) {
            if (temp->next == temp) {
                delete temp;
                head = NULL;
            }
            else {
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
            }

            cout << "Process removed!\n";
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    cout << "Process not found!\n";
}
int main() {
    Node* head = NULL;

    int choice, id, burst, quantum;

    do {
        cout << "\n===== ROUND ROBIN CPU SCHEDULING =====";
        cout << "\n1. Add Process";
        cout << "\n2. Display Processes";
        cout << "\n3. Execute Round Robin";
        cout << "\n4. Remove Process";
        cout << "\n5. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Process ID: ";
            cin >> id;

            cout << "Enter Burst Time: ";
            cin >> burst;

            if (burst <= 0) {
                cout << "Invalid burst time!\n";
                break;
            }

            insertProcess(head, id, burst);
            cout << "Process added!\n";
            break;

        case 2:
            displayProcesses(head);
            break;

        case 3:
            cout << "Enter Time Quantum: ";
            cin >> quantum;

            executeRoundRobin(head, quantum);
            break;

        case 4:
            cout << "Enter Process ID to remove: ";
            cin >> id;

            removeProcess(head, id);
            break;

        case 5:
            cout << "Program ended!";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 5);

    return 0;
}
