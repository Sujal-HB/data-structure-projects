#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEAP_SIZE 100

typedef struct
{
    char name[100];
    int priority;
} Patient;

typedef struct AVLNode
{
    Patient patient;
    struct AVLNode *left, *right;
    int height;
} AVLNode;

// AVL Tree
int height(AVLNode *N)
{
    return (N == NULL) ? 0 : N->height;
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

AVLNode *newAVLNode(char name[], int priority)
{
    AVLNode *node = (AVLNode *)malloc(sizeof(AVLNode));
    strcpy(node->patient.name, name);
    node->patient.priority = priority;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode *rightRotate(AVLNode *y)
{
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLNode *leftRotate(AVLNode *x)
{
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalance(AVLNode *N)
{
    return (N == NULL) ? 0 : height(N->left) - height(N->right);
}

AVLNode *insertAVL(AVLNode *node, char name[], int priority)
{
    if (node == NULL)
        return newAVLNode(name, priority);

    if (priority < node->patient.priority)
        node->left = insertAVL(node->left, name, priority);
    else if (priority > node->patient.priority)
        node->right = insertAVL(node->right, name, priority);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && priority < node->left->patient.priority)
        return rightRotate(node);
    if (balance < -1 && priority > node->right->patient.priority)
        return leftRotate(node);
    if (balance > 1 && priority > node->left->patient.priority)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && priority < node->right->patient.priority)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Min Heap Tree
typedef struct
{
    Patient heap[MAX_HEAP_SIZE];
    int size;
} MinHeap;

void swap(Patient *a, Patient *b)
{
    Patient temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(MinHeap *h, int index)
{
    while (index > 0 && h->heap[(index - 1) / 2].priority > h->heap[index].priority)
    {
        swap(&h->heap[index], &h->heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

void heapifyDown(MinHeap *h, int index)
{
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < h->size && h->heap[left].priority < h->heap[smallest].priority)
        smallest = left;
    if (right < h->size && h->heap[right].priority < h->heap[smallest].priority)
        smallest = right;

    if (smallest != index)
    {
        swap(&h->heap[index], &h->heap[smallest]);
        heapifyDown(h, smallest);
    }
}

void insertHeap(MinHeap *h, char name[], int priority)
{
    if (h->size == MAX_HEAP_SIZE)
    {
        printf("Heap full!\n");
        return;
    }
    strcpy(h->heap[h->size].name, name);
    h->heap[h->size].priority = priority;
    heapifyUp(h, h->size);
    h->size++;
}

Patient extractMin(MinHeap *h)
{
    if (h->size == 0)
    {
        Patient p = {"No Patient", -1};
        return p;
    }
    Patient root = h->heap[0];
    h->heap[0] = h->heap[h->size - 1];
    h->size--;
    heapifyDown(h, 0);
    return root;
}

int main()
{
    AVLNode *root = NULL;
    MinHeap heap;
    heap.size = 0;

    int n;
    printf("Enter number of patients: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Error: No patients available!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        char name[100];
        int priority;
        printf("Enter patient %d name: ", i + 1);
        scanf("%s", name);
        printf("Enter patient %d priority: ", i + 1);
        scanf("%d", &priority);

        root = insertAVL(root, name, priority);
        insertHeap(&heap, name, priority);
    }

    int option;
    while (1)
    {
        printf("\nEnter 1 to get next patient, 0 to exit: ");
        scanf("%d", &option);
        if (option == 0)
        {
            printf("Exiting...\n");
            break;
        }
        else if (option == 1)
        {
            if (heap.size == 0)
            {
                printf("No patients left!\n");
                break;
            }
            else
            {
                Patient next = extractMin(&heap);
                printf("Next patient: %s (Priority: %d)\n", next.name, next.priority);
            }
        }
        else
        {
            printf("Invalid option. Please enter 1 or 0.\n");
        }
    }

    return 0;
}