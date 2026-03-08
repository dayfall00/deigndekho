//EXP 1 – Sorting Techniques (Insertion, Selection, Bubble, Quick, Merge, Counting)
// EXP 1 : Sorting Techniques
#include <stdio.h>

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min]) min = j;
        int t = a[i]; a[i] = a[min]; a[min] = t;
    }
}

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j+1]) {
                int t = a[j]; a[j] = a[j+1]; a[j+1] = t;
            }
}

int partition(int a[], int l, int r) {
    int pivot = a[r], i = l - 1;
    for (int j = l; j < r; j++) {
        if (a[j] <= pivot) {
            i++;
            int t = a[i]; a[i] = a[j]; a[j] = t;
        }
    }
    int t = a[i+1]; a[i+1] = a[r]; a[r] = t;
    return i + 1;
}
void quickSort(int a[], int l, int r) {
    if (l < r) {
        int pi = partition(a, l, r);
        quickSort(a, l, pi - 1);
        quickSort(a, pi + 1, r);
    }
}

void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[100], R[100];
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        a[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}
void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        merge(a, l, m, r);
    }
}

void countingSort(int a[], int n) {
    int max = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > max) max = a[i];

    int count[1000] = {0};
    for (int i = 0; i < n; i++) count[a[i]]++;

    int idx = 0;
    for (int i = 0; i <= max; i++)
        while (count[i]--) a[idx++] = i;
}

int main() {
    int a[20], n, ch;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    printf("\n1.Insertion 2.Selection 3.Bubble 4.Quick 5.Merge 6.Counting\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    switch (ch) {
        case 1: insertionSort(a, n); break;
        case 2: selectionSort(a, n); break;
        case 3: bubbleSort(a, n); break;
        case 4: quickSort(a, 0, n - 1); break;
        case 5: mergeSort(a, 0, n - 1); break;
        case 6: countingSort(a, n); break;
        default: printf("Invalid choice\n"); return 0;
    }
    printf("Sorted array: ");
    printArray(a, n);
    return 0;
}

/*________________________________________
EXP 2 – Searching Techniques
(Linear, Binary iterative & recursive)
// EXP 2 : Searching Techniques
#include <stdio.h>

int linearSearch(int a[], int n, int key) {
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

int binarySearchIter(int a[], int n, int key) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (a[m] == key) return m;
        else if (a[m] < key) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

int binarySearchRec(int a[], int l, int r, int key) {
    if (l > r) return -1;
    int m = (l + r) / 2;
    if (a[m] == key) return m;
    if (key < a[m]) return binarySearchRec(a, l, m - 1, key);
    return binarySearchRec(a, m + 1, r, key);
}

int main() {
    int a[50], n, key, ch;
    printf("Enter number of elements (sorted for binary search): ");
    scanf("%d", &n);
    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    printf("Enter key to search: ");
    scanf("%d", &key);

    printf("1.Linear 2.Binary Iterative 3.Binary Recursive\n");
    scanf("%d", &ch);

    int pos = -1;
    if (ch == 1) pos = linearSearch(a, n, key);
    else if (ch == 2) pos = binarySearchIter(a, n, key);
    else if (ch == 3) pos = binarySearchRec(a, 0, n - 1, key);

    if (pos == -1) printf("Element not found\n");
    else printf("Element found at index %d\n", pos);
    return 0;
}
________________________________________
EXP 3 – Singly Linked List
(Insertion / Deletion at beg, end, position, traversal, reverse, search)
// EXP 3 : Singly Linked List
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};
struct Node *head = NULL;

struct Node* createNode(int x) {
    struct Node *n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x; n->next = NULL;
    return n;
}

void insertBeg(int x) {
    struct Node *n = createNode(x);
    n->next = head;
    head = n;
}
void insertEnd(int x) {
    struct Node *n = createNode(x);
    if (head == NULL) { head = n; return; }
    struct Node *t = head;
    while (t->next) t = t->next;
    t->next = n;
}
void insertPos(int x, int pos) {
    if (pos == 1) { insertBeg(x); return; }
    struct Node *t = head;
    for (int i = 1; t && i < pos - 1; i++) t = t->next;
    if (!t) { printf("Invalid position\n"); return; }
    struct Node *n = createNode(x);
    n->next = t->next;
    t->next = n;
}
void deleteBeg() {
    if (!head) { printf("List empty\n"); return; }
    struct Node *t = head;
    head = head->next;
    free(t);
}
void deleteEnd() {
    if (!head) { printf("List empty\n"); return; }
    if (!head->next) { free(head); head = NULL; return; }
    struct Node *t = head;
    while (t->next->next) t = t->next;
    free(t->next);
    t->next = NULL;
}
void deletePos(int pos) {
    if (pos == 1) { deleteBeg(); return; }
    struct Node *t = head;
    for (int i = 1; t && i < pos - 1; i++) t = t->next;
    if (!t || !t->next) { printf("Invalid position\n"); return; }
    struct Node *d = t->next;
    t->next = d->next;
    free(d);
}
void traverse(struct Node *p) {
    while (p) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}
void traverseReverse(struct Node *p) {
    if (!p) return;
    traverseReverse(p->next);
    printf("%d ", p->data);
}
void search(int key) {
    struct Node *t = head;
    int pos = 1;
    while (t) {
        if (t->data == key) {
            printf("Found at position %d\n", pos);
            return;
        }
        t = t->next; pos++;
    }
    printf("Not found\n");
}

int main() {
    int ch, x, pos, key;
    while (1) {
        printf("\n1.InsertBeg 2.InsertEnd 3.InsertPos 4.DelBeg 5.DelEnd 6.DelPos\n");
        printf("7.Traverse 8.TraverseReverse 9.Search 10.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1: printf("Data: "); scanf("%d",&x); insertBeg(x); break;
            case 2: printf("Data: "); scanf("%d",&x); insertEnd(x); break;
            case 3: printf("Data & position: "); scanf("%d%d",&x,&pos); insertPos(x,pos); break;
            case 4: deleteBeg(); break;
            case 5: deleteEnd(); break;
            case 6: printf("Position: "); scanf("%d",&pos); deletePos(pos); break;
            case 7: traverse(head); break;
            case 8: traverseReverse(head); printf("\n"); break;
            case 9: printf("Key: "); scanf("%d",&key); search(key); break;
            case 10: return 0;
            default: printf("Invalid\n");
        }
    }
}
________________________________________
EXP 4 – Circular & Doubly Linked List
// EXP 4 : Circular and Doubly Linked List
#include <stdio.h>
#include <stdlib.h>

/* -------- Circular Singly List -------- */
struct CNode {
    int data;
    struct CNode *next;
};
struct CNode *chead = NULL;

struct CNode* cCreate(int x) {
    struct CNode *n = (struct CNode*)malloc(sizeof(struct CNode));
    n->data = x; n->next = n;
    return n;
}
void cInsertBeg(int x) {
    struct CNode *n = cCreate(x);
    if (!chead) { chead = n; return; }
    struct CNode *t = chead;
    while (t->next != chead) t = t->next;
    n->next = chead;
    t->next = n;
    chead = n;
}
void cInsertEnd(int x) {
    struct CNode *n = cCreate(x);
    if (!chead) { chead = n; return; }
    struct CNode *t = chead;
    while (t->next != chead) t = t->next;
    t->next = n;
    n->next = chead;
}
void cTraverse() {
    if (!chead) { printf("Empty\n"); return; }
    struct CNode *t = chead;
    do {
        printf("%d ", t->data);
        t = t->next;
    } while (t != chead);
    printf("\n");
}

/* -------- Doubly Linked List -------- */
struct DNode {
    int data;
    struct DNode *prev, *next;
};
struct DNode *dhead = NULL;

struct DNode* dCreate(int x) {
    struct DNode *n = (struct DNode*)malloc(sizeof(struct DNode));
    n->data = x; n->prev = n->next = NULL;
    return n;
}
void dInsertBeg(int x) {
    struct DNode *n = dCreate(x);
    if (!dhead) { dhead = n; return; }
    n->next = dhead;
    dhead->prev = n;
    dhead = n;
}
void dInsertEnd(int x) {
    struct DNode *n = dCreate(x);
    if (!dhead) { dhead = n; return; }
    struct DNode *t = dhead;
    while (t->next) t = t->next;
    t->next = n;
    n->prev = t;
}
void dDeleteBeg() {
    if (!dhead) return;
    struct DNode *t = dhead;
    dhead = dhead->next;
    if (dhead) dhead->prev = NULL;
    free(t);
}
void dDeleteEnd() {
    if (!dhead) return;
    struct DNode *t = dhead;
    while (t->next) t = t->next;
    if (t->prev) t->prev->next = NULL;
    else dhead = NULL;
    free(t);
}
void dTraverse() {
    struct DNode *t = dhead;
    while (t) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int main() {
    int ch, x;
    while (1) {
        printf("\n1.C-InsertBeg 2.C-InsertEnd 3.C-Traverse\n");
        printf("4.D-InsertBeg 5.D-InsertEnd 6.D-DelBeg 7.D-DelEnd 8.D-Traverse 9.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1: scanf("%d",&x); cInsertBeg(x); break;
            case 2: scanf("%d",&x); cInsertEnd(x); break;
            case 3: cTraverse(); break;
            case 4: scanf("%d",&x); dInsertBeg(x); break;
            case 5: scanf("%d",&x); dInsertEnd(x); break;
            case 6: dDeleteBeg(); break;
            case 7: dDeleteEnd(); break;
            case 8: dTraverse(); break;
            case 9: return 0;
        }
    }
}
________________________________________
EXP 5 – Polynomial Addition & Merge Two Linked Lists
// EXP 5 : Polynomial addition using linked list and merge two lists
#include <stdio.h>
#include <stdlib.h>

struct Poly {
    int coeff, pow;
    struct Poly *next;
};

struct Poly* createNode(int c, int p) {
    struct Poly *n = (struct Poly*)malloc(sizeof(struct Poly));
    n->coeff = c; n->pow = p; n->next = NULL;
    return n;
}
void insertTerm(struct Poly **head, int c, int p) {
    struct Poly *n = createNode(c, p);
    if (*head == NULL) { *head = n; return; }
    struct Poly *t = *head;
    while (t->next) t = t->next;
    t->next = n;
}
struct Poly* addPoly(struct Poly *p1, struct Poly *p2) {
    struct Poly *res = NULL;
    while (p1 && p2) {
        if (p1->pow == p2->pow) {
            insertTerm(&res, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next; p2 = p2->next;
        } else if (p1->pow > p2->pow) {
            insertTerm(&res, p1->coeff, p1->pow);
            p1 = p1->next;
        } else {
            insertTerm(&res, p2->coeff, p2->pow);
            p2 = p2->next;
        }
    }
    while (p1) { insertTerm(&res, p1->coeff, p1->pow); p1 = p1->next; }
    while (p2) { insertTerm(&res, p2->coeff, p2->pow); p2 = p2->next; }
    return res;
}
void displayPoly(struct Poly *p) {
    while (p) {
        printf("%dx^%d", p->coeff, p->pow);
        if (p->next) printf(" + ");
        p = p->next;
    }
    printf("\n");
}

/* merge two sorted lists of integers */
struct Node {
    int data;
    struct Node *next;
};
struct Node* merge(struct Node *a, struct Node *b) {
    if (!a) return b;
    if (!b) return a;
    struct Node *res = NULL;
    if (a->data <= b->data) {
        res = a;
        res->next = merge(a->next, b);
    } else {
        res = b;
        res->next = merge(a, b->next);
    }
    return res;
}

int main() {
    struct Poly *p1 = NULL, *p2 = NULL, *sum = NULL;
    int n1, n2, c, p;
    printf("Enter number of terms in polynomial 1: ");
    scanf("%d",&n1);
    for (int i=0;i<n1;i++) {
        printf("coeff pow: "); scanf("%d%d",&c,&p);
        insertTerm(&p1, c, p);
    }
    printf("Enter number of terms in polynomial 2: ");
    scanf("%d",&n2);
    for (int i=0;i<n2;i++) {
        printf("coeff pow: "); scanf("%d%d",&c,&p);
        insertTerm(&p2, c, p);
    }
    sum = addPoly(p1,p2);
    printf("P1 = "); displayPoly(p1);
    printf("P2 = "); displayPoly(p2);
    printf("Sum = "); displayPoly(sum);
    return 0;
}
________________________________________
EXP 6 – Stack Using Array & Linked List
// EXP 6 : Stack using Array and Linked List
#include <stdio.h>
#include <stdlib.h>
#define MAX 50

/* array stack */
int stack[MAX], top = -1;
void pushA(int x) {
    if (top == MAX-1) { printf("Overflow\n"); return; }
    stack[++top] = x;
}
int popA() {
    if (top == -1) { printf("Underflow\n"); return -1; }
    return stack[top--];
}

/* linked list stack */
struct Node { int data; struct Node *next; };
struct Node *head = NULL;
void pushL(int x) {
    struct Node *n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x; n->next = head; head = n;
}
int popL() {
    if (!head) { printf("Underflow\n"); return -1; }
    struct Node *t = head; int x = t->data;
    head = head->next; free(t); return x;
}

int main() {
    int ch, s, x;
    printf("1.Array stack 2.Linked list stack: ");
    scanf("%d",&s);
    while (1) {
        printf("1.Push 2.Pop 3.Exit\n"); scanf("%d",&ch);
        switch (ch) {
            case 1: printf("Data: "); scanf("%d",&x);
                    if (s==1) pushA(x); else pushL(x); break;
            case 2: x = (s==1)?popA():popL();
                    if (x!=-1) printf("Popped: %d\n",x); break;
            case 3: return 0;
        }
    }
}
________________________________________
EXP 7 – Stack Applications
(Infix→Postfix, Postfix evaluation, Parenthesis balancing)
// EXP 7 : Stack Applications
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100
int top = -1;
char stack[MAX];

void push(char c){ stack[++top] = c; }
char pop(){ return (top==-1)?'\0':stack[top--]; }
char peek(){ return (top==-1)?'\0':stack[top]; }

int precedence(char c){
    if(c=='^') return 3;
    if(c=='*'||c=='/'||c=='%') return 2;
    if(c=='+'||c=='-') return 1;
    return 0;
}

void infixToPostfix(char infix[], char postfix[]){
    int k=0; char c;
    for(int i=0; (c=infix[i])!='\0'; i++){
        if (isalnum(c)) postfix[k++]=c;
        else if (c=='(') push(c);
        else if (c==')'){
            while (peek()!='(') postfix[k++]=pop();
            pop(); // remove '('
        } else { // operator
            while (precedence(peek()) >= precedence(c))
                postfix[k++]=pop();
            push(c);
        }
    }
    while (top!=-1) postfix[k++]=pop();
    postfix[k]='\0';
}

int evalPostfix(char exp[]){
    int st[MAX], t=-1;
    for(int i=0; exp[i]; i++){
        char c = exp[i];
        if (isdigit(c)) st[++t]=c-'0';
        else{
            int b=st[t--], a=st[t--], r;
            switch(c){
                case '+': r=a+b; break;
                case '-': r=a-b; break;
                case '*': r=a*b; break;
                case '/': r=a/b; break;
                default: r=0;
            }
            st[++t]=r;
        }
    }
    return st[t];
}

int isBalanced(char exp[]){
    top=-1;
    for (int i=0; exp[i]; i++){
        char c = exp[i];
        if (c=='('||c=='{'||c=='[') push(c);
        else if (c==')'||c=='}'||c==']'){
            if (top==-1) return 0;
            char p = pop();
            if ((c==')'&&p!='(')||(c=='}'&&p!='{')||(c==']'&&p!='['))
                return 0;
        }
    }
    return top==-1;
}

int main(){
    char infix[100], postfix[100];
    int ch;
    printf("1.Infix to Postfix 2.Eval Postfix 3.Check Parenthesis\n");
    scanf("%d",&ch);
    getchar(); // clear newline
    if (ch==1){
        printf("Enter infix: "); gets(infix);
        top=-1;
        infixToPostfix(infix,postfix);
        printf("Postfix: %s\n",postfix);
    } else if (ch==2){
        printf("Enter postfix (single-digit numbers): "); gets(postfix);
        printf("Value = %d\n",evalPostfix(postfix));
    } else if (ch==3){
        printf("Expression: "); gets(infix);
        if (isBalanced(infix)) printf("Balanced\n");
        else printf("Not balanced\n");
    }
    return 0;
}
________________________________________
EXP 8 – Tower of Hanoi (Recursion)
// EXP 8 : Tower of Hanoi
#include <stdio.h>

void toh(int n, char from, char aux, char to) {
    if (n == 0) return;
    toh(n-1, from, to, aux);
    printf("Move disk %d from %c to %c\n", n, from, to);
    toh(n-1, aux, from, to);
}

int main() {
    int n;
    printf("Number of disks: ");
    scanf("%d",&n);
    toh(n, 'A', 'B', 'C');
    return 0;
}
________________________________________
EXP 9 – Linear Queue Using Array & Linked List
// EXP 9 : Linear Queue using Array and Linked List
#include <stdio.h>
#include <stdlib.h>
#define MAX 50

/* array queue */
int q[MAX], front=-1, rear=-1;
void enqA(int x){
    if (rear==MAX-1) { printf("Overflow\n"); return; }
    if (front==-1) front=0;
    q[++rear]=x;
}
int deqA(){
    if (front==-1 || front>rear){ printf("Underflow\n"); return -1; }
    return q[front++];
}

/* linked list queue */
struct Node { int data; struct Node* next; };
struct Node *f=NULL,*r=NULL;
void enqL(int x){
    struct Node *n=(struct Node*)malloc(sizeof(struct Node));
    n->data=x; n->next=NULL;
    if (!f) f=r=n;
    else { r->next=n; r=n; }
}
int deqL(){
    if (!f){ printf("Underflow\n"); return -1; }
    struct Node *t=f; int x=t->data;
    f=f->next; if (!f) r=NULL; free(t); return x;
}

int main(){
    int type, ch, x;
    printf("1.Array queue 2.Linked list queue: "); scanf("%d",&type);
    while (1){
        printf("1.Enqueue 2.Dequeue 3.Exit\n"); scanf("%d",&ch);
        if (ch==1){
            printf("Data: "); scanf("%d",&x);
            if (type==1) enqA(x); else enqL(x);
        } else if (ch==2){
            x = (type==1)?deqA():deqL();
            if (x!=-1) printf("Dequeued: %d\n",x);
        } else return 0;
    }
}
________________________________________
EXP 10 – Circular Queue, Deque, Priority Queue
// EXP 10 : Circular Queue, Deque and Priority Queue
#include <stdio.h>
#define MAX 50

/* circular queue */
int cq[MAX], front=-1, rear=-1;
int isFull(){ return (front==0 && rear==MAX-1) || (front==rear+1); }
int isEmpty(){ return front==-1; }
void cEnq(int x){
    if (isFull()){ printf("Overflow\n"); return; }
    if (front==-1) front=0;
    rear=(rear+1)%MAX;
    cq[rear]=x;
}
int cDeq(){
    if (isEmpty()){ printf("Underflow\n"); return -1; }
    int x=cq[front];
    if (front==rear) front=rear=-1;
    else front=(front+1)%MAX;
    return x;
}

/* simple array based deque (front, rear at ends) */
int dq[MAX], f=-1, r=-1;
void insertFront(int x){
    if ((f==0 && r==MAX-1)||(f==r+1)){ printf("Deque full\n"); return; }
    if (f==-1){ f=r=0; }
    else if (f==0) f=MAX-1;
    else f--;
    dq[f]=x;
}
void insertRear(int x){
    if ((f==0 && r==MAX-1)||(f==r+1)){ printf("Deque full\n"); return; }
    if (f==-1){ f=r=0; }
    else if (r==MAX-1) r=0;
    else r++;
    dq[r]=x;
}
int deleteFront(){
    if (f==-1){ printf("Deque empty\n"); return -1; }
    int x=dq[f];
    if (f==r) f=r=-1;
    else if (f==MAX-1) f=0;
    else f++;
    return x;
}
int deleteRear(){
    if (f==-1){ printf("Deque empty\n"); return -1; }
    int x=dq[r];
    if (f==r) f=r=-1;
    else if (r==0) r=MAX-1;
    else r--;
    return x;
}

/* priority queue (smaller value = higher priority) */
int pq[MAX], psize=0;
void pEnq(int x){
    int i=psize-1;
    while (i>=0 && pq[i]>x){ pq[i+1]=pq[i]; i--; }
    pq[i+1]=x; psize++;
}
int pDeq(){
    if (psize==0){ printf("Empty\n"); return -1; }
    return pq[--psize]; // remove lowest priority (largest value)
}

int main(){
    int ch,x;
    printf("1.CircularQ 2.Deque 3.PriorityQ: ");
    scanf("%d",&ch);
    if (ch==1){
        int op;
        while(1){
            printf("1.Enq 2.Deq 3.Exit\n"); scanf("%d",&op);
            if(op==1){ scanf("%d",&x); cEnq(x);}
            else if(op==2){ x=cDeq(); if(x!=-1) printf("%d\n",x);}
            else break;
        }
    } else if (ch==2){
        int op;
        while(1){
            printf("1.InsFront 2.InsRear 3.DelFront 4.DelRear 5.Exit\n");
            scanf("%d",&op);
            if(op==1){ scanf("%d",&x); insertFront(x);}
            else if(op==2){ scanf("%d",&x); insertRear(x);}
            else if(op==3){ x=deleteFront(); if(x!=-1) printf("%d\n",x);}
            else if(op==4){ x=deleteRear(); if(x!=-1) printf("%d\n",x);}
            else break;
        }
    } else {
        int op;
        while(1){
            printf("1.Enq 2.Deq 3.Exit\n"); scanf("%d",&op);
            if(op==1){ scanf("%d",&x); pEnq(x);}
            else if(op==2){ x=pDeq(); if(x!=-1) printf("%d\n",x);}
            else break;
        }
    }
    return 0;
}
________________________________________
EXP 11 – Binary Search Tree (All Operations)
// EXP 11 : Binary Search Tree
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left,*right;
};

struct Node* create(int x){
    struct Node *n=(struct Node*)malloc(sizeof(struct Node));
    n->data=x; n->left=n->right=NULL; return n;
}
struct Node* insert(struct Node* root,int x){
    if (!root) return create(x);
    if (x < root->data) root->left = insert(root->left,x);
    else if (x > root->data) root->right = insert(root->right,x);
    return root;
}
struct Node* minNode(struct Node *node){
    while(node && node->left) node=node->left;
    return node;
}
struct Node* delete(struct Node* root,int key){
    if(!root) return root;
    if(key<root->data) root->left=delete(root->left,key);
    else if(key>root->data) root->right=delete(root->right,key);
    else{
        if(!root->left){
            struct Node* t=root->right; free(root); return t;
        } else if(!root->right){
            struct Node* t=root->left; free(root); return t;
        } else{
            struct Node* t=minNode(root->right);
            root->data=t->data;
            root->right=delete(root->right,t->data);
        }
    }
    return root;
}
void inorder(struct Node* root){
    if(root){ inorder(root->left); printf("%d ",root->data); inorder(root->right);}
}
void preorder(struct Node* root){
    if(root){ printf("%d ",root->data); preorder(root->left); preorder(root->right);}
}
void postorder(struct Node* root){
    if(root){ postorder(root->left); postorder(root->right); printf("%d ",root->data);}
}
int countNodes(struct Node* root){
    if(!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}
int countInternal(struct Node* root){
    if(!root || (!root->left && !root->right)) return 0;
    return 1 + countInternal(root->left) + countInternal(root->right);
}
int countExternal(struct Node* root){
    if(!root) return 0;
    if(!root->left && !root->right) return 1;
    return countExternal(root->left)+countExternal(root->right);
}
int height(struct Node* root){
    if(!root) return -1;
    int lh=height(root->left), rh=height(root->right);
    return (lh>rh?lh:rh)+1;
}
struct Node* search(struct Node* root,int key){
    if(!root || root->data==key) return root;
    if(key<root->data) return search(root->left,key);
    else return search(root->right,key);
}

int main(){
    struct Node* root=NULL; int ch,x;
    while(1){
        printf("\n1.Insert 2.Delete 3.Inorder 4.Preorder 5.Postorder\n");
        printf("6.Total nodes 7.Internal 8.External 9.Height 10.Search 11.Smallest 12.Largest 13.Exit\n");
        scanf("%d",&ch);
        switch(ch){
            case 1: scanf("%d",&x); root=insert(root,x); break;
            case 2: scanf("%d",&x); root=delete(root,x); break;
            case 3: inorder(root); printf("\n"); break;
            case 4: preorder(root); printf("\n"); break;
            case 5: postorder(root); printf("\n"); break;
            case 6: printf("Total=%d\n",countNodes(root)); break;
            case 7: printf("Internal=%d\n",countInternal(root)); break;
            case 8: printf("External=%d\n",countExternal(root)); break;
            case 9: printf("Height=%d\n",height(root)); break;
            case 10: scanf("%d",&x); 
                     if(search(root,x)) printf("Found\n"); else printf("Not found\n"); break;
            case 11: if(root) printf("Smallest=%d\n",minNode(root)->data); break;
            case 12: {
                        struct Node* t=root;
                        if(!t) break;
                        while(t->right) t=t->right;
                        printf("Largest=%d\n",t->data);
                     } break;
            case 13: return 0;
        }
    }
}
________________________________________
EXP 12 – Heap Sort (Max Heap)
// EXP 12 : Heap Sort (Max Heap)
#include <stdio.h>

void swap(int *a,int *b){ int t=*a;*a=*b;*b=t; }

void heapify(int a[], int n, int i){
    int largest=i;
    int l=2*i+1, r=2*i+2;
    if(l<n && a[l]>a[largest]) largest=l;
    if(r<n && a[r]>a[largest]) largest=r;
    if(largest!=i){
        swap(&a[i],&a[largest]);
        heapify(a,n,largest);
    }
}
void buildMaxHeap(int a[], int n){
    for(int i=n/2-1;i>=0;i--)
        heapify(a,n,i);
}
void heapSort(int a[], int n){
    buildMaxHeap(a,n);
    for(int i=n-1;i>0;i--){
        swap(&a[0],&a[i]);
        heapify(a,i,0);
    }
}

int main(){
    int a[50],n;
    printf("Enter n: "); scanf("%d",&n);
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    heapSort(a,n);
    printf("Sorted: ");
    for(int i=0;i<n;i++) printf("%d ",a[i]);
    return 0;
}
________________________________________
EXP 13 – Graph Traversal (BFS & DFS) – Adjacency Matrix
// EXP 13 : Graph Traversal BFS & DFS
#include <stdio.h>
#define MAX 20

int adj[MAX][MAX], visited[MAX], n;

void DFS(int v){
    printf("%d ", v);
    visited[v]=1;
    for(int i=0;i<n;i++)
        if(adj[v][i] && !visited[i])
            DFS(i);
}

void BFS(int s){
    int q[MAX], front=0,rear=0;
    for(int i=0;i<n;i++) visited[i]=0;
    q[rear++]=s; visited[s]=1;
    while(front<rear){
        int v=q[front++];
        printf("%d ",v);
        for(int i=0;i<n;i++)
            if(adj[v][i] && !visited[i]){
                visited[i]=1;
                q[rear++]=i;
            }
    }
}

int main(){
    int edges,u,v,start;
    printf("Enter number of vertices: "); scanf("%d",&n);
    printf("Enter number of edges: "); scanf("%d",&edges);
    for(int i=0;i<edges;i++){
        scanf("%d%d",&u,&v);
        adj[u][v]=adj[v][u]=1;
    }
    printf("Start vertex: "); scanf("%d",&start);
    for(int i=0;i<n;i++) visited[i]=0;
    printf("DFS: "); DFS(start); printf("\n");
    printf("BFS: "); BFS(start); printf("\n");
    return 0;
}
________________________________________
EXP 14 – Minimum Spanning Tree (Prim & Kruskal)
// EXP 14 : MST using Prim's and Kruskal's algorithm
#include <stdio.h>
#define INF 999

int parent[20];

int find(int i){
    while(parent[i]!=i) i=parent[i];
    return i;
}
void unionSet(int i,int j){
    int a=find(i), b=find(j);
    parent[a]=b;
}

void kruskal(int cost[20][20], int n){
    int mincost=0, edges=0;
    for(int i=0;i<n;i++) parent[i]=i;

    while(edges < n-1){
        int min=INF,a=-1,b=-1;
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)
                if(find(i)!=find(j) && cost[i][j]<min){
                    min=cost[i][j]; a=i; b=j;
                }
        unionSet(a,b);
        printf("Edge %d: (%d,%d) cost=%d\n",edges+1,a,b,min);
        mincost+=min; edges++;
    }
    printf("Kruskal Min cost = %d\n",mincost);
}

void prim(int cost[20][20], int n){
    int selected[20]={0};
    selected[0]=1;
    int edges=0,mincost=0;
    while(edges<n-1){
        int min=INF,x=0,y=0;
        for(int i=0;i<n;i++)
            if(selected[i])
                for(int j=0;j<n;j++)
                    if(!selected[j] && cost[i][j]<min){
                        min=cost[i][j]; x=i; y=j;
                    }
        printf("Edge %d: (%d,%d) cost=%d\n",edges+1,x,y,min);
        selected[y]=1; mincost+=min; edges++;
    }
    printf("Prim Min cost = %d\n",mincost);
}

int main(){
    int n,cost[20][20],i,j,ch;
    printf("Enter number of vertices: "); scanf("%d",&n);
    printf("Enter cost adjacency matrix (999 for no edge):\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&cost[i][j]);
    printf("1.Prim 2.Kruskal: "); scanf("%d",&ch);
    if(ch==1) prim(cost,n);
    else kruskal(cost,n);
    return 0;
}

*/