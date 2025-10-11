#include <stdio.h>
#include <stdlib.h>

// Define a maximum size for our call queue
#define MAX_QUEUE_SIZE 5

// Structure for the circular queue
typedef struct {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int size; // To easily check if the queue is full or empty
} CircularQueue;

// Function to create and initialize a queue
CircularQueue* createQueue() {
    CircularQueue* q = (CircularQueue*)malloc(sizeof(CircularQueue));
    q->front = -1;
    q->rear = -1;
    q->size = 0;
    return q;
}

// Function to check if the queue is full
int isFull(CircularQueue* q) {
    return q->size == MAX_QUEUE_SIZE;
}

// Function to check if the queue is empty
int isEmpty(CircularQueue* q) {
    return q->size == 0;
}

/**
 * @brief Adds a new call's customer ID to the queue.
 *
 * This function handles the circular nature of the queue and
 * detects overflow, printing a message if the queue is full.
 * @param q A pointer to the CircularQueue.
 * @param customerId The integer ID of the customer call to add.
 */
void addCall(CircularQueue* q, int customerId) {
    // Detect overflow and print an appropriate message if the queue is full.
    if (isFull(q)) {
        printf("-> ERROR: Queue is full. Please wait.\n");
        return;
    }

    // Handle insertion in a previously empty queue
    if (isEmpty(q)) {
        q->front = 0;
    }
    
    // Properly handle the circular nature of the queue for the rear pointer.
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    
    // Add the new call's customer ID to the queue.
    q->items[q->rear] = customerId;
    q->size++;
    
    printf("-> SUCCESS: Call added for customer %d.\n", customerId);
}

// Removes a call from the front of the queue
void removeCall(CircularQueue* q) {
    if (isEmpty(q)) {
        printf("-> INFO: Queue is empty. No customers to serve.\n");
        return;
    }

    int customerId = q->items[q->front];
    q->size--;
    
    if (isEmpty(q)) { // If it was the last element
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    }
    
    printf("-> SUCCESS: Removed customer %d.\n", customerId);
}

// Displays the current calls in the queue
void displayQueue(CircularQueue* q) {
    printf("--- Current Call Queue ---\n");
    if (isEmpty(q)) {
        printf("   (Queue is empty)\n");
        return;
    }
    
    printf("   Customers waiting: ");
    int i = q->front;
    for (int count = 0; count < q->size; count++) {
        printf("%d ", q->items[i]);
        i = (i + 1) % MAX_QUEUE_SIZE;
    }
    printf("\n   (Front of queue is %d)\n", q->items[q->front]);
}

// Displays the user menu
void printMenu() {
    printf("\n--- Call Center Menu ---\n");
    printf("1. Add a new call\n");
    printf("2. Remove the next call\n");
    printf("3. Display current queue\n");
    printf("4. Exit\n");
    printf("------------------------\n");
    printf("Enter your choice: ");
}

int main() {
    CircularQueue* callQueue = createQueue();
    int choice = 0;
    int customerId = 0;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("   Enter customer ID to add: ");
                scanf("%d", &customerId);
                addCall(callQueue, customerId);
                break;
            case 2:
                removeCall(callQueue);
                break;
            case 3:
                displayQueue(callQueue);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                free(callQueue);
                return 0; // Exit the program
            default:
                printf("-> ERROR: Invalid choice. Please enter a number between 1 and 4.\n");
                break;
        }
    }

    return 0;
}