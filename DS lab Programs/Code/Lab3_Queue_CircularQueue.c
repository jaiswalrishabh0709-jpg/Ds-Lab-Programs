/* Lab 3:
   A. Linear queue of integers using an array - Insert, Delete, Display
   B. Circular queue of integers using an array - Insert, Delete, Display
   Both print messages for queue empty and queue overflow */
#include <stdio.h>
#define SIZE 5

/* ---------- A. Linear Queue ---------- */
int q[SIZE];
int front = -1, rear = -1;

void qInsert(int item)
{
    if (rear == SIZE - 1)
    {
        printf("Queue Overflow! Cannot insert %d\n", item);
        return;
    }
    if (front == -1)
        front = 0;
    q[++rear] = item;
    printf("%d inserted into the queue\n", item);
}

void qDelete()
{
    if (front == -1 || front > rear)
    {
        printf("Queue is Empty! Nothing to delete\n");
        return;
    }
    printf("Deleted element: %d\n", q[front++]);
    if (front > rear) /* queue became empty, reset */
        front = rear = -1;
}

void qDisplay()
{
    int i;
    if (front == -1)
    {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue elements: ");
    for (i = front; i <= rear; i++)
        printf("%d ", q[i]);
    printf("\n");
}

void linearQueue()
{
    int choice, item;
    while (1)
    {
        printf("\n--- LINEAR QUEUE MENU ---\n");
        printf("1.Insert  2.Delete  3.Display  4.Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter element to insert: ");
            scanf("%d", &item);
            qInsert(item);
            break;
        case 2:
            qDelete();
            break;
        case 3:
            qDisplay();
            break;
        case 4:
            return;
        default:
            printf("Invalid choice\n");
        }
    }
}

/* ---------- B. Circular Queue ---------- */
int cq[SIZE];
int cfront = -1, crear = -1;

void cqInsert(int item)
{
    if ((crear + 1) % SIZE == cfront)
    {
        printf("Circular Queue Overflow! Cannot insert %d\n", item);
        return;
    }
    if (cfront == -1)
        cfront = 0;
    crear = (crear + 1) % SIZE;
    cq[crear] = item;
    printf("%d inserted into the circular queue\n", item);
}

void cqDelete()
{
    if (cfront == -1)
    {
        printf("Circular Queue is Empty! Nothing to delete\n");
        return;
    }
    printf("Deleted element: %d\n", cq[cfront]);
    if (cfront == crear) /* only one element was there */
        cfront = crear = -1;
    else
        cfront = (cfront + 1) % SIZE;
}

void cqDisplay()
{
    int i;
    if (cfront == -1)
    {
        printf("Circular Queue is Empty\n");
        return;
    }
    printf("Circular Queue elements: ");
    i = cfront;
    while (1)
    {
        printf("%d ", cq[i]);
        if (i == crear)
            break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}

void circularQueue()
{
    int choice, item;
    while (1)
    {
        printf("\n--- CIRCULAR QUEUE MENU ---\n");
        printf("1.Insert  2.Delete  3.Display  4.Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter element to insert: ");
            scanf("%d", &item);
            cqInsert(item);
            break;
        case 2:
            cqDelete();
            break;
        case 3:
            cqDisplay();
            break;
        case 4:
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
        printf("\n===== LAB 3 =====\n");
        printf("1.Linear Queue  2.Circular Queue  3.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1)
            linearQueue();
        else if (choice == 2)
            circularQueue();
        else if (choice == 3)
        {
            printf("Exiting...\n");
            return 0;
        }
        else
            printf("Invalid choice\n");
    }
}
