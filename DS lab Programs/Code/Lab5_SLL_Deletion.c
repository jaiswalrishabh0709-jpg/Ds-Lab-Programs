/* Lab 5: Singly Linked List
   a. Create a linked list
   b. Delete the first element, a specified element and the last element
   c. Display the contents of the linked list */
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void insertEnd(int data)
{
    struct node *temp = (struct node *)malloc(sizeof(struct node)), *p;
    temp->data = data;
    temp->next = NULL;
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

void deleteFirst()
{
    struct node *temp;
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    temp = head;
    head = head->next;
    printf("Deleted first element: %d\n", temp->data);
    free(temp);
}

void deleteLast()
{
    struct node *p, *prev = NULL;
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    p = head;
    while (p->next != NULL)
    {
        prev = p;
        p = p->next;
    }
    if (prev == NULL) /* only one node */
        head = NULL;
    else
        prev->next = NULL;
    printf("Deleted last element: %d\n", p->data);
    free(p);
}

void deleteValue(int key)
{
    struct node *p = head, *prev = NULL;
    while (p != NULL && p->data != key)
    {
        prev = p;
        p = p->next;
    }
    if (p == NULL)
    {
        printf("Element %d not found\n", key);
        return;
    }
    if (prev == NULL)
        head = p->next;
    else
        prev->next = p->next;
    printf("Deleted element: %d\n", key);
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
    int choice, key;
    while (1)
    {
        printf("\n--- SINGLY LINKED LIST MENU ---\n");
        printf("1.Create  2.Delete First  3.Delete Specified Element\n");
        printf("4.Delete Last  5.Display  6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            create();
            break;
        case 2:
            deleteFirst();
            break;
        case 3:
            printf("Enter element to delete: ");
            scanf("%d", &key);
            deleteValue(key);
            break;
        case 4:
            deleteLast();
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
