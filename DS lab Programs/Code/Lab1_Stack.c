/* Lab 1: Stack using an array - Push, Pop, Display
   Prints messages for stack overflow and stack underflow */
#include <stdio.h>
#define SIZE 5

int stack[SIZE];
int top = -1;

void push(int item)
{
    if (top == SIZE - 1)
    {
        printf("Stack Overflow! Cannot push %d\n", item);
        return;
    }
    stack[++top] = item;
    printf("%d pushed onto the stack\n", item);
}

void pop()
{
    if (top == -1)
    {
        printf("Stack Underflow! Stack is empty\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

void display()
{
    int i;
    if (top == -1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements (top to bottom): ");
    for (i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int main()
{
    int choice, item;
    while (1)
    {
        printf("\n--- STACK MENU ---\n");
        printf("1.Push  2.Pop  3.Display  4.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter element to push: ");
            scanf("%d", &item);
            push(item);
            break;
        case 2:
            pop();
            break;
        case 3:
            display();
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
