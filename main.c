#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 100

// Structure for a message node
struct Message {
    char data[MAX_MESSAGE_LENGTH];
    struct Message* next;
};

// Pointers for front and rear of the queue
struct Message* front = NULL;
struct Message* rear = NULL;

// Function to create a new message node
struct Message* createMessage(char* msg) {
    struct Message* newNode = (struct Message*)malloc(sizeof(struct Message));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    strcpy(newNode->data, msg);
    newNode->next = NULL;
    return newNode;
}

// Enqueue: Add a message to the queue
void enqueue(char* msg) {
    struct Message* newMessage = createMessage(msg);
    if (newMessage == NULL) return;

    if (rear == NULL) {
        front = rear = newMessage;
    } else {
        rear->next = newMessage;
        rear = newMessage;
    }
    printf("Message enqueued successfully.\n");
}

// Dequeue: Remove a message from the queue
void dequeue() {
    if (front == NULL) {
        printf("Queue is empty. No message to dequeue.\n");
        return;
    }
    struct Message* temp = front;
    printf("Dequeued message: %s\n", front->data);
    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
}

// Display the current queue
void displayQueue() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Current Messages in Queue:\n");
    struct Message* temp = front;
    while (temp != NULL) {
        printf("- %s\n", temp->data);
        temp = temp->next;
    }
}

// Main function
int main() {
    int choice;
    char msg[MAX_MESSAGE_LENGTH];

    while (1) {
        printf("\n--- Message Queue System ---\n");
        printf("1. Enqueue Message\n");
        printf("2. Dequeue Message\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline after integer input

        switch (choice) {
            case 1:
                printf("Enter message: ");
                fgets(msg, MAX_MESSAGE_LENGTH, stdin);
                msg[strcspn(msg, "\n")] = '\0'; // remove newline
                enqueue(msg);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                displayQueue();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
