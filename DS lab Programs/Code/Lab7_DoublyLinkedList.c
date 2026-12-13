/* Lab 7: Doubly Linked List
   a. Create a doubly linked list
   b. Insert a new node to the left of a node
   c. Delete the node based on a specific value
   d. Display the contents of the list */
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev, *next;
};

struct node *head = NULL;

struct node *newNode(int data)
{
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    temp->data = data;
    temp->prev = temp->next = NULL;
    return temp;
}

void insertEnd(int data)
{
    struct node *temp = newNode(data), *p;
    if (head == NULL)
    {
        head = temp;
        return;
    }
    p = head;
    while (p->next != NULL)
        p = p->next;
    p->next = temp;
    temp->prev = p;
}

void create()
{
    int n, i, data;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (i = 1; i <= n; i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        insertEnd(data);
    }
    printf("Doubly linked list created\n");
}

void insertLeft(int key, int data)
{
    struct node *p = head, *temp;
    while (p != NULL && p->data != key)
        p = p->next;
    if (p == NULL)
    {
        printf("Node %d not found\n", key);
        return;
    }
    temp = newNode(data);
    temp->next = p;
    temp->prev = p->prev;
    if (p->prev != NULL)
        p->prev->next = temp;
    else
        head = temp; /* inserting before the first node */
    p->prev = temp;
    printf("%d inserted to the left of %d\n", data, key);
}

void deleteValue(int key)
{
    struct node *p = head;
    while (p != NULL && p->data != key)
        p = p->next;
    if (p == NULL)
    {
        printf("Node %d not found\n", key);
        return;
    }
    if (p->prev != NULL)
        p->prev->next = p->next;
    else
        head = p->next;
    if (p->next != NULL)
        p->next->prev = p->prev;
    printf("Deleted node: %d\n", key);
    free(p);
}

void display()
{
    struct node *p = head;
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    printf("Doubly Linked List: NULL <-> ");
    while (p != NULL)
    {
        printf("%d <-> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main()
{
    int choice, key, data;
    while (1)
    {
        printf("\n--- DOUBLY LINKED LIST MENU ---\n");
        printf("1.Create  2.Insert to Left of a Node\n");
        printf("3.Delete by Value  4.Display  5.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            create();
            break;
        case 2:
            printf("Enter the node value to insert left of: ");
            scanf("%d", &key);
            printf("Enter new data: ");
            scanf("%d", &data);
            insertLeft(key, data);
            break;
        case 3:
            printf("Enter value to delete: ");
            scanf("%d", &key);
            deleteValue(key);
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
