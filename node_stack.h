#include <stdio.h>
#include <malloc.h>
#include <string>


const int def_node_stack_capacity = 8;

struct Node_Stack {
    Node **arr;
    int capacity;
    int free_i;

};

void        Resize_Node_Stack   (Node_Stack *stk);
Node_Stack  *Node_Stack_Init    ();
Node        *Pop_node           (Node_Stack *stk);
void        Push_node           (Node_Stack *stk, Node *node);
void        Node_dump           (Node *node, int line, int i);

void Node_Stack_Dump(Node_Stack *stk, int line = -1) {
    for (int i = 0; i < 60; i++) {
        printf(GREEN "=");
    }
    printf(WHITE "\n\n");

    printf( "Node_Stack\n"
            "LINE:      %d\n"
            "FREE_I:    %d\n"
            "capacity:  %d\n\n\n", line, stk->free_i, stk->capacity);

    for (int i = 0; i < stk->free_i; i++) {
        Node_dump(stk->arr[i], line, i);
    }

    for (int i = 0; i < 60; i++) {
        printf(GREEN "=");
    }
    printf(WHITE "\n\n");
}

void Resize_Node_Stack(Node_Stack *stk) {
    stk->arr = (Node **) realloc(stk->arr, stk->capacity * 2 * sizeof(Node *));

    stk->capacity *= 2;

    if (stk->arr == NULL) {
        perror(UNDERLINED_RED "ERROR DURING REALLOCING" WHITE);
    }
}

Node_Stack *Node_Stack_Init() {
    Node **arr = (Node **) calloc(def_node_stack_capacity, sizeof(Node *));
    #ifdef ONDEBUG
    if (arr == NULL) {
        perror(UNDERLINED_RED "UNABLE TO CALLOC NODES STACK" WHITE);
    }
    #endif

    // Node_Stack stk = {.arr = arr, .capacity = def_node_stack_capacity, .free_i = 0};
    Node_Stack *stk = (Node_Stack *) calloc(1, sizeof(Node_Stack));
    stk->arr = arr;
    stk->capacity = def_node_stack_capacity;
    stk->free_i = 0;

    return stk;
}

Node *Pop_node(Node_Stack *stk) {
    if (stk->capacity < 1 || stk->free_i < 1) perror(UNDERLINED_RED "Node_Stack ERROR" WHITE);

    Node *ans = stk->arr[stk->free_i - 1];

    stk->free_i--;

    return ans;
}

void Push_node(Node_Stack *stk, Node *node) {

    #ifdef ONDEBUG
    if (stk->capacity < 0 || stk->free_i < 0) perror(UNDERLINED_RED "Node_Stack ERROR" WHITE);
    if (node == NULL) perror(UNDERLINED_RED "NODE POINTER IS NULL" WHITE);
    if (stk == NULL)  perror(UNDERLINED_RED "STK POINTER IS NULL" WHITE);
    #endif

    if (stk->free_i == stk->capacity) {
        Resize_Node_Stack(stk);
    }

    stk->arr[stk->free_i] = node;

    stk->free_i++;
}