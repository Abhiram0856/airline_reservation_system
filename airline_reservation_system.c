#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20

//------------------------------------------------------
// Input Clear Function
//------------------------------------------------------
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

//------------------------------------------------------
// Booking Structure (Linked List)
//------------------------------------------------------
typedef struct Booking {
    int id;
    char name[50];
    char flight[10];
    struct Booking* next;
} Booking;

Booking* head = NULL;

//------------------------------------------------------
// Queue (Waiting List)
//------------------------------------------------------
typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

Queue q = {-1, -1};

int isEmpty() { return q.front == -1; }
int isFull() { return q.rear == MAX - 1; }

void enqueue(int x) {
    if (isFull()) {
        printf("Waiting list full!\n");
        return;
    }
    if (q.front == -1) q.front = 0;
    q.data[++q.rear] = x;
}

int dequeue() {
    if (isEmpty()) return -1;

    int x = q.data[q.front];

    if (q.front == q.rear)
        q.front = q.rear = -1;
    else
        q.front++;

    return x;
}

//------------------------------------------------------
// Graph (Flight Routes)
//------------------------------------------------------
typedef struct Node {
    int dest;
    struct Node* next;
} Node;

Node* graph[MAX] = {NULL};

void addRoute(int src, int dest) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->dest = dest;
    n->next = graph[src];
    graph[src] = n;
}

//------------------------------------------------------
// 1. Book Flight
//------------------------------------------------------
void bookFlight() {
    Booking* b = (Booking*)malloc(sizeof(Booking));

    printf("Enter Passenger ID: ");
    if (scanf("%d", &b->id) != 1) {
        printf("Invalid ID input.\n");
        clearInput();
        free(b);
        return;
    }
    clearInput();

    printf("Enter Passenger Name: ");
    scanf("%s", b->name);

    printf("Enter Flight Code: ");
    scanf("%s", b->flight);

    b->next = head;
    head = b;

    printf("Flight booked successfully.\n");
}

//------------------------------------------------------
// Search Helper
//------------------------------------------------------
Booking* search(int id) {
    Booking* temp = head;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

//------------------------------------------------------
// 2. Cancel Booking
//------------------------------------------------------
void cancelBooking() {
    int id;
    printf("Enter ID to cancel booking: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    Booking *temp = head, *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("Booking not found. Added to waiting list.\n");
        enqueue(id);
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Booking cancelled successfully.\n");

    if (!isEmpty()) {
        printf("Waiting list ID %d can now book.\n", dequeue());
    }
}

//------------------------------------------------------
// 3. Modify Booking
//------------------------------------------------------
void modifyBooking() {
    int id;
    printf("Enter ID to modify: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    Booking* b = search(id);
    if (!b) {
        printf("Booking not found.\n");
        return;
    }

    printf("Enter new name: ");
    scanf("%s", b->name);

    printf("Enter new flight code: ");
    scanf("%s", b->flight);

    printf("Booking updated successfully.\n");
}

//------------------------------------------------------
// 4. Check Booking
//------------------------------------------------------
void checkBooking() {
    int id;
    printf("Enter ID to check: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    Booking* b = search(id);
    if (b)
        printf("Found: %s | Flight: %s\n", b->name, b->flight);
    else
        printf("Booking not found.\n");
}

//------------------------------------------------------
// 5. Show All Bookings
//------------------------------------------------------
void showAllBookings() {
    Booking* temp = head;

    if (!temp) {
        printf("No bookings found.\n");
        return;
    }

    printf("\n--- All Bookings ---\n");
    while (temp) {
        printf("ID: %d | Name: %s | Flight: %s\n",
               temp->id, temp->name, temp->flight);
        temp = temp->next;
    }
}

//------------------------------------------------------
// 6. Generate Report
//------------------------------------------------------
void generateReport() {
    printf("\n========== AIRLINE REPORT ==========\n");

    int count = 0;
    Booking* temp = head;
    while (temp) {
        count++;
        temp = temp->next;
    }
    printf("Total Confirmed Bookings: %d\n", count);

    printf("\nPassenger List:\n");
    temp = head;
    while (temp) {
        printf("ID: %d | Name: %s | Flight: %s\n",
               temp->id, temp->name, temp->flight);
        temp = temp->next;
    }

    int waiting = 0;
    if (!isEmpty())
        waiting = q.rear - q.front + 1;

    printf("\nPassengers in Waiting List: %d\n", waiting);

    int routes = 0;
    for (int i = 0; i < MAX; i++) {
        Node* n = graph[i];
        while (n) {
            routes++;
            n = n->next;
        }
    }
    printf("Available Flight Routes: %d\n", routes);

    printf("====================================\n");
}

//------------------------------------------------------
// Main Menu
//------------------------------------------------------
int main() {
    int choice;

    addRoute(0, 1);
    addRoute(1, 2);
    addRoute(2, 3);

    while (1) {
        printf("\n========== Airline Reservation System ==========\n");
        printf("1. Book a Flight\n");
        printf("2. Cancel Booking\n");
        printf("3. Check Booking\n");
        printf("4. Modify Booking\n");
        printf("5. Show All Bookings\n");
        printf("6. Generate Report\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice!\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: bookFlight(); break;
            case 2: cancelBooking(); break;
            case 3: checkBooking(); break;
            case 4: modifyBooking(); break;
            case 5: showAllBookings(); break;
            case 6: generateReport(); break;
            case 7:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
