#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Tree Node Definition ---
typedef struct TreeNode {
    char character;
    int frequency;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// --- Queue Implementation for Level-Order ---
// A queue is needed for building the tree level-by-level and for traversal.
typedef struct QueueNode {
    TreeNode* tree_node;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode *front, *rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, TreeNode* tn) {
    QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
    temp->tree_node = tn;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

TreeNode* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    QueueNode* temp = q->front;
    TreeNode* tn = temp->tree_node;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return tn;
}

// --- Task A: Algorithm to build the binary tree ---
TreeNode* buildTree(const char* input) {
    if (input == NULL || strlen(input) == 0) {
        return NULL;
    }

    TreeNode* root = NULL;
    // Use an array as a hash map to find existing character nodes in O(1) time
    TreeNode* charMap[256] = {NULL}; 
    
    Queue* q = createQueue();

    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (c == '\0') continue; // Stop if we hit the end of the string

        // If character already exists, just increment its frequency
        if (charMap[(unsigned char)c] != NULL) {
            charMap[(unsigned char)c]->frequency++;
        } else {
            // This is a new character
            TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
            newNode->character = c;
            newNode->frequency = 1;
            newNode->left = newNode->right = NULL;
            
            // Store the new node's address for quick lookup
            charMap[(unsigned char)c] = newNode;

            // Insert the new node into the tree at the first available spot
            if (root == NULL) {
                root = newNode;
            } else {
                // Get the parent from the front of the queue
                TreeNode* parent = q->front->tree_node;
                if (parent->left == NULL) {
                    parent->left = newNode;
                } else { // parent->right must be NULL
                    parent->right = newNode;
                    dequeue(q); // Parent is full, remove it
                }
            }
            enqueue(q, newNode); // Add the new node to be a future parent
        }
    }
    free(q);
    return root;
}

// --- Task B: Function to perform level-order traversal ---
void levelOrderTraversal(TreeNode* root) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    Queue* q = createQueue();
    enqueue(q, root);
    int isFirstElement = 1; // To handle comma spacing correctly

    while (q->front != NULL) {
        TreeNode* current = dequeue(q);

        if (!isFirstElement) {
            printf(", ");
        }
        printf("(%c, %d)", current->character, current->frequency);
        isFirstElement = 0;

        if (current->left != NULL) {
            enqueue(q, current->left);
        }
        if (current->right != NULL) {
            enqueue(q, current->right);
        }
    }
    printf("\n");
    free(q);
}


int main() {
    char userInput[200]; // Buffer to store user's string

    // --- Get input from the user ---
    printf("Enter a string to analyze: ");
    fgets(userInput, sizeof(userInput), stdin);

    // Remove the trailing newline character that fgets() reads
    userInput[strcspn(userInput, "\n")] = 0;
    
    // --- a. Build the tree from the user's input ---
    TreeNode* root = buildTree(userInput);
    
    // --- b. Perform level order traversal and print ---
    printf("\nLevel order traversal (character, frequency):\n");
    levelOrderTraversal(root);
    
    // Note: A complete solution should also include a function to free the tree's memory.
    
    return 0;
}