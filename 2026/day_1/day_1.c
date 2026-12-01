#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode {
    int value;
    int count;
    struct ListNode* next;
} ListNode;

void read_input(FILE* input, ListNode* head);
void list_init(ListNode* head);
void insert_to_list(ListNode* head, int value);
ListNode* sort_list(ListNode* head, int desc);
void free_list(ListNode* head);

int main()
{
    FILE* input = fopen("day_1.txt", "r");
    ListNode* head = malloc(sizeof(ListNode));
    list_init(head);

    read_input(input, head);

    // Multiply 3 most common IDs
    head = sort_list(head, 1);
    int result = head->value * head->next->value * head->next->next->value;
    printf("Part 1: %d\n", result);

    // Multiply 3 least common IDs
    head = sort_list(head, 0);
    result = head->value * head->next->value * head->next->next->value;
    printf("Part 2: %d\n", result);

    free_list(head);
    fclose(input);

    return 0;
}

void read_input(FILE* input, ListNode* head)
{
    char inputStr[100];
    ListNode* current_node = head;

    // Get and store first ID
    fgets(inputStr, 100, input);
    head->value = strtol(inputStr, NULL, 10);
    head->count = 1;

    while (fgets(inputStr, 100, input)) {
        int number = strtol(inputStr, NULL, 10);
        insert_to_list(head, number);
    }
}

void list_init(ListNode* head)
{
    head->value = -1;
    head->count = 0;
    head->next = NULL;
}

void insert_to_list(ListNode* head, int value)
{
    ListNode* current_node = head;
    while (current_node->next != NULL) {
        if (current_node->value == value) {
            current_node->count++;
            break;
        }
        current_node = current_node->next;
    }

    // Check for last element
    if (current_node->next == NULL) {
        if (current_node->value == value) {
            current_node->count++;
        } else {
            ListNode* new_node = malloc(sizeof(ListNode));
            new_node->value = value;
            new_node->count = 1;
            new_node->next = NULL;

            current_node->next = new_node;
        }
    }
}

// Simple insertion sort (descending order)
// Really didn't have energy to implement DLL, so here we go :D
ListNode* sort_list(ListNode* head, int desc)
{
    // Just for beginning of the sorting
    ListNode* dummy = malloc(sizeof(ListNode));
    dummy->value = 0;
    dummy->count = desc ? INT_MAX : INT_MIN;
    dummy->next = head;

    int last_sorted = desc ? INT_MAX : INT_MIN;

    ListNode* previous = dummy;
    ListNode* current = head;

    while (current != NULL) {
        if (desc ? (current->count <= last_sorted) : (current->count >= last_sorted)) {
            last_sorted = current->count;
            previous = current;
            current = current->next;
            continue;
        }

        // Find insertion position
        ListNode* position = dummy;
        while(desc ? (current->count <= position->next->count) : (current->count >= position->next->count)) {
            position = position->next;
        }

        // Remove current from it's current position
        previous->next = current->next;

        // Insert it at correct position
        current->next = position->next;
        position->next = current;

        current = previous->next;
    }

    ListNode* new_head = dummy->next;
    free(dummy);

    return new_head;
}

void free_list(ListNode* head)
{
    ListNode* current_node = head;
    while (current_node != NULL) {
        ListNode* tmp = current_node;
        current_node = tmp->next;
        free(tmp);
    }
}