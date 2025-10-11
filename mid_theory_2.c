#include <stdio.h>
#include <stdlib.h>

// Node structure for the singly linked list
struct Node {
    int songId;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int id) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->songId = id;
    newNode->next = NULL;
    return newNode;
}

// Function to print the linked list
void printPlaylist(struct Node* head) {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    struct Node* current = head;
    while (current != NULL) {
        printf("%d", current->songId);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

/**
 * @brief Reverses a segment of a linked list from position m to n.
 *
 * @param head_ref Pointer to the head pointer of the list.
 * @param m The starting position of the segment to reverse (1-based).
 * @param n The ending position of the segment to reverse (1-based).
 */
void reversePlaylistSegment(struct Node** head_ref, int m, int n) {
    if (*head_ref == NULL || m >= n) {
        return; // Nothing to do
    }

    struct Node* current = *head_ref;
    struct Node* prev = NULL;
    int i = 1;

    // 1. Traverse to the node just before the m-th node
    while (i < m && current != NULL) {
        prev = current;
        current = current->next;
        i++;
    }

    // Pointers to help reconnect the list segments later
    struct Node* node_before_m = prev;
    struct Node* node_m = current;

    // 2. Reverse the sublist from position m to n
    prev = NULL;
    struct Node* next_node = NULL;
    while (i <= n && current != NULL) {
        next_node = current->next;
        current->next = prev;
        prev = current;
        current = next_node;
        i++;
    }

    // 3. Reconnect the reversed segment back to the main list
    if (node_before_m != NULL) {
        node_before_m->next = prev; // `prev` is now the new head of the segment
    } else {
        *head_ref = prev; // If m=1, the head of the entire list changes
    }

    if (node_m != NULL) {
        node_m->next = current; // `current` is the node right after the n-th node
    }
}


int main() {
    int numSongs = 0;
    struct Node* head = NULL;
    struct Node* tail = NULL; // Tail pointer to add new songs efficiently

    // --- Create Playlist from User Input ---
    printf("How many songs are in the playlist? ");
    scanf("%d", &numSongs);

    if (numSongs > 0) {
        printf("Enter the %d song IDs, one by one:\n", numSongs);
        for (int i = 0; i < numSongs; i++) {
            int id;
            printf("Song %d ID: ", i + 1);
            scanf("%d", &id);
            struct Node* newNode = createNode(id);

            if (head == NULL) { // If the list is empty
                head = newNode;
                tail = newNode;
            } else { // Add the new song to the end
                tail->next = newNode;
                tail = newNode;
            }
        }
    }

    // --- Get m and n from the user ---
    int m, n;
    printf("\nEnter the starting position (m) for reversal: ");
    scanf("%d", &m);
    printf("Enter the ending position (n) for reversal: ");
    scanf("%d", &n);

    // --- Perform and display the operation ---
    printf("\nOriginal Playlist: ");
    printPlaylist(head);

    reversePlaylistSegment(&head, m, n);
    
    printf("Modified Playlist: ");
    printPlaylist(head);

    // --- Free allocated memory ---
    struct Node* current = head;
    struct Node* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    return 0;
}