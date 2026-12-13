/* Lab 6:
   A. Singly Linked List - Sort, Reverse, Concatenation of two lists
   B. Singly Linked List to simulate Stack and Queue operations */
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *newNode(int data)
{
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    temp->data = data;
    temp->next = NULL;
    return temp;
}

struct node *insertEnd(struct node *head, int data)
{
    struct node *temp = newNode(data), *p;
    if (head == NULL)
        return temp;
    p = head;
    while (p->next != NULL)
        p = p->next;
    p->next = temp;
    return head;
}

struct node *create(char name)
{
    struct node *head = NULL;
    int n, i, data;
    printf("Enter number of nodes in list %c: ", name);
    scanf("%d", &n);
    for (i = 1; i <= n; i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        head = insertEnd(head, data);
    }
    return head;
}

void display(struct node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    while (head != NULL)
    {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

/* ---------- A. Sort, Reverse, Concatenate ---------- */
void sortList(struct node *head)
{
    struct node *i, *j;
    int t;
    for (i = head; i != NULL; i = i->next)
        for (j = i->next; j != NULL; j = j->next)
            if (i->data > j->data)
            {
                t = i->data;
                i->data = j->data;
                j->data = t;
            }
}

struct node *reverseList(struct node *head)
{
    struct node *prev = NULL, *cur = head, *next;
    while (cur != NULL)
    {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

struct node *concat(struct node *h1, struct node *h2)
{
    struct node *p;
    if (h1 == NULL)
        return h2;
    p = h1;
    while (p->next != NULL)
        p = p->next;
    p->next = h2;
    return h1;
}

void listOperations()
{
    struct node *list1 = NULL, *list2 = NULL;
    int choice;
    while (1)
    {
        printf("\n--- LIST OPERATIONS MENU ---\n");
        printf("1.Create List 1  2.Create List 2  3.Sort List 1\n");
        printf("4.Reverse List 1  5.Concatenate List 1 and List 2\n");
        printf("6.Display List 1  7.Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            list1 = create('1');
            break;
        case 2:
            list2 = create('2');
            break;
        case 3:
            sortList(list1);
            printf("Sorted List 1: ");
            display(list1);
            break;
        case 4:
            list1 = reverseList(list1);
            printf("Reversed List 1: ");
            display(list1);
            break;
        case 5:
            list1 = concat(list1, list2);
            list2 = NULL;
            printf("Concatenated List: ");
            display(list1);
            break;
        case 6:
            printf("List 1: ");
            display(list1);
            break;
        case 7:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

/* ---------- B. Stack and Queue using linked list ---------- */
struct node *top = NULL;                   /* stack */
struct node *front = NULL, *rear = NULL;   /* queue */

void push(int data)
{
    struct node *temp = newNode(data);
    temp->next = top;
    top = temp;
    printf("%d pushed onto stack\n", data);
}

void pop()
{
    struct node *temp;
    if (top == NULL)
    {
        printf("Stack Underflow! Stack is empty\n");
        return;
    }
    temp = top;
    top = top->next;
    printf("Popped element: %d\n", temp->data);
    free(temp);
}

void enqueue(int data)
{
    struct node *temp = newNode(data);
    if (rear == NULL)
        front = rear = temp;
    else
    {
        rear->next = temp;
        rear = temp;
    }
    printf("%d inserted into queue\n", data);
}

void dequeue()
{
    struct node *temp;
    if (front == NULL)
    {
        printf("Queue is Empty! Nothing to delete\n");
        return;
    }
    temp = front;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void stackQueue()
{
    int choice, data;
    while (1)
    {
        printf("\n--- STACK & QUEUE USING LINKED LIST ---\n");
        printf("1.Push  2.Pop  3.Display Stack\n");
        printf("4.Enqueue  5.Dequeue  6.Display Queue  7.Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter element: ");
            scanf("%d", &data);
            push(data);
            break;
        case 2:
            pop();
            break;
        case 3:
            printf("Stack (top first): ");
            display(top);
            break;
        case 4:
            printf("Enter element: ");
            scanf("%d", &data);
            enqueue(data);
            break;
        case 5:
            dequeue();
            break;
        case 6:
            printf("Queue (front first): ");
            display(front);
            break;
        case 7:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

int main()
{
    int choice;
    while (1)
    {
        printf("\n===== LAB 6 =====\n");
        printf("1.Sort/Reverse/Concatenate  2.Stack & Queue using SLL  3.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1)
            listOperations();
        else if (choice == 2)
            stackQueue();
        else if (choice == 3)
        {
            printf("Exiting...\n");
            return 0;
        }
        else
            printf("Invalid choice\n");
    }
}
