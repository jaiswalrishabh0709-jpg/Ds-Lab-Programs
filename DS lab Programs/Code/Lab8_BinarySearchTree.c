/* Lab 8: Binary Search Tree
   a. Construct a binary search tree
   b. Traverse the tree using in-order, pre-order and post-order
   c. Display the elements in the tree */
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node *newNode(int data)
{
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}

struct node *insert(struct node *root, int data)
{
    if (root == NULL)
        return newNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    else
        printf("Duplicate value %d ignored\n", data);
    return root;
}

void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

/* Displays the tree sideways: right subtree on top, root on the left */
void displayTree(struct node *root, int level)
{
    int i;
    if (root == NULL)
        return;
    displayTree(root->right, level + 1);
    for (i = 0; i < level; i++)
        printf("     ");
    printf("%d\n", root->data);
    displayTree(root->left, level + 1);
}

int main()
{
    struct node *root = NULL;
    int choice, n, i, data;
    while (1)
    {
        printf("\n--- BINARY SEARCH TREE MENU ---\n");
        printf("1.Construct BST  2.In-order  3.Pre-order\n");
        printf("4.Post-order  5.Display Tree  6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter number of elements: ");
            scanf("%d", &n);
            printf("Enter %d elements: ", n);
            for (i = 0; i < n; i++)
            {
                scanf("%d", &data);
                root = insert(root, data);
            }
            printf("BST constructed\n");
            break;
        case 2:
            printf("In-order traversal: ");
            inorder(root);
            printf("\n");
            break;
        case 3:
            printf("Pre-order traversal: ");
            preorder(root);
            printf("\n");
            break;
        case 4:
            printf("Post-order traversal: ");
            postorder(root);
            printf("\n");
            break;
        case 5:
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("Tree (rotated 90 degrees, root on the left):\n");
                displayTree(root, 0);
            }
            break;
        case 6:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
