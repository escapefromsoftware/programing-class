// sennkei list

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int val;
    struct node* next;
}Node;

Node* head = NULL;

Node* createN(int x){
    Node* newnode;
    newnode = (Node*)malloc(sizeof(Node));
    newnode->val = x;
    newnode->next = NULL;
    return newnode;
}

void initL(int n){
    int x, i;
    Node* p;
    scanf("%d", &x);
    head = createN(x);
    p = head;
    for (i = 1;i < n;i++){
        scanf("%d", &x);
        p->next = createN(x);
        p = p->next;
    }
}

void freeL(){
    Node* p;
    while (head != NULL){
        p = head->next;
        free(head);
        head = p;
    }
}

void printN(Node* a){
    if (a == NULL) printf("NULL\n");
    else printf("%d\n", a->val);
}

void printL(){
    Node* p = head;
    while (p != NULL){
        printf("%d ", p->val);
        p = p->next;
    }
    printf("\n");
}

Node* getN(int n){
    int i;
    Node* p;
    p = head;
    for (i = 1;i < n;i++){
        p = p->next;
    }
    return p;
}

int main(void){
    int i, n, x1;
    Node* k;
    scanf("%d", &n);
    initL(n);
    printL();
    scanf("%d", &x1);
    k = getN(x1);
    printN(k);
    freeL();
    return 0;
}
