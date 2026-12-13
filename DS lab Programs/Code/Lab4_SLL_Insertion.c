/* Lab 4: Singly Linked List
   a. Create a linked list
   b. Insert a node at first position, at any position and at end
   c. Display the contents of the linked list */
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node *newNode(int data)
{
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    temp->data = data;
    temp->next = NULL;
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
    printf("Linked list created\n");
}

void insertFirst(int data)
{
    struct node *temp = newNode(data);
    temp->next = head;
    head = temp;
    printf("%d inserted at first position\n", data);
}

void insertAtPos(int data, int pos)
{
    struct node *temp, *p = head;
    int i;
    if (pos == 1)
    {
        insertFirst(data);
        return;
    }
    for (i = 1; i < pos - 1 && p != NULL; i++)
        p = p->next;
    if (p == NULL)
    {
        printf("Invalid position\n");
        return;
    }
    temp = newNode(data);
    temp->next = p->next;
    p->next = temp;
    printf("%d inserted at position %d\n", data, pos);
}

void display()
{
    struct node *p = head;
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    printf("Linked List: ");
    while (p != NULL)
    {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main()
{
    int choice, data, pos;
    while (1)
    {
        printf("\n--- SINGLY LINKED LIST MENU ---\n");
        printf("1.Create  2.Insert at First  3.Insert at Position\n");
        printf("4.Insert at End  5.Display  6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            create();
            break;
        case 2:
            printf("Enter data: ");
            scanf("%d", &data);
            insertFirst(data);
            break;
        case 3:
            printf("Enter data and position: ");
            scanf("%d %d", &data, &pos);
            insertAtPos(data, pos);
            break;
        case 4:
            printf("Enter data: ");
            scanf("%d", &data);
            insertEnd(data);
            printf("%d inserted at end\n", data);
            break;
        case 5:
            display();
            break;
        case 6:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
