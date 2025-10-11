#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 10
#define OPERATION_MAX_LEN 20

// Stack structure for storing operation strings
typedef struct {
    char items[MAX_STACK_SIZE][OPERATION_MAX_LEN];
    int top;
} Stack;

Stack* createStack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->top = -1;
    return s;
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

void push(Stack* s, const char* operation) {
    if (s->top >= MAX_STACK_SIZE - 1) {
        printf("-> ERROR: Stack is full.\n");
        return;
    }
    strcpy(s->items[++s->top], operation);
}

const char* pop(Stack* s) {
    if (isEmpty(s)) {
        return NULL;
    }
    return s->items[s->top--];
}

const char* peek(Stack* s) {
    if (isEmpty(s)) {
        return "none"; // Return a placeholder for clean output
    }
    return s->items[s->top];
}

void clearStack(Stack* s) {
    s->top = -1;
}

void performOperation(Stack* undoStack, Stack* redoStack, const char* operation) {
    push(undoStack, operation);
    // Any new action clears the redo history. This is standard behavior.
    if (!isEmpty(redoStack)) {
        clearStack(redoStack);
        printf("-> INFO: Redo history has been cleared.\n");
    }
    printf("-> SUCCESS: Performed operation \"%s\".\n", operation);
}

void undo(Stack* undoStack, Stack* redoStack) {
    if (isEmpty(undoStack)) {
        printf("-> INFO: Nothing to undo.\n");
        return;
    }
    // Pop the operation from undo and immediately push it to redo
    char tempOperation[OPERATION_MAX_LEN];
    strcpy(tempOperation, pop(undoStack));
    push(redoStack, tempOperation);
    
    printf("-> SUCCESS: Undone operation \"%s\".\n", tempOperation);
    printf("   Next operation that can be undone: \"%s\"\n", peek(undoStack));
}

void redo(Stack* undoStack, Stack* redoStack) {
    if (isEmpty(redoStack)) {
        printf("-> INFO: Nothing to redo.\n");
        return;
    }
    // Pop the operation from redo and immediately push it to undo
    char tempOperation[OPERATION_MAX_LEN];
    strcpy(tempOperation, pop(redoStack));
    push(undoStack, tempOperation);

    printf("-> SUCCESS: Redone operation \"%s\".\n", tempOperation);
    printf("   Next operation that can be redone: \"%s\"\n", peek(redoStack));
}

// Displays the current contents of both stacks
void viewStacks(Stack* undoStack, Stack* redoStack) {
    printf("\n--- Current Stacks State ---\n");
    printf("Undo Stack (Top -> Bottom): ");
    if(isEmpty(undoStack)) {
        printf("(empty)");
    } else {
        for(int i = undoStack->top; i >= 0; i--) {
            printf("[%s] ", undoStack->items[i]);
        }
    }
    printf("\n");

    printf("Redo Stack (Top -> Bottom): ");
    if(isEmpty(redoStack)) {
        printf("(empty)");
    } else {
        for(int i = redoStack->top; i >= 0; i--) {
            printf("[%s] ", redoStack->items[i]);
        }
    }
    printf("\n--------------------------\n");
}


// --- Interactive Menu ---
void printMenu() {
    printf("\n--- Undo/Redo System Menu ---\n");
    printf("1. Perform a new operation\n");
    printf("2. Undo last operation\n");
    printf("3. Redo last operation\n");
    printf("4. View Stacks\n");
    printf("5. Exit\n");
    printf("-----------------------------\n");
    printf("Enter your choice: ");
}

int main() {
    Stack* undoStack = createStack();
    Stack* redoStack = createStack();
    int choice = 0;
    int opCounter = 1; // To auto-generate operation names like "op1", "op2"

    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) { // Basic error check for non-numeric input
            printf("-> ERROR: Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }
        
        char newOperation[OPERATION_MAX_LEN];

        switch (choice) {
            case 1:
                sprintf(newOperation, "op%d", opCounter++);
                performOperation(undoStack, redoStack, newOperation);
                break;
            case 2:
                undo(undoStack, redoStack);
                break;
            case 3:
                redo(undoStack, redoStack);
                break;
            case 4:
                viewStacks(undoStack, redoStack);
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                free(undoStack);
                free(redoStack);
                return 0;
            default:
                printf("-> ERROR: Invalid choice. Please select an option from 1 to 5.\n");
                break;
        }
    }
    return 0;
}