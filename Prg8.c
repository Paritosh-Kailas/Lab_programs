#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

static int insert(Node **root, int value)
{
    Node *node;

    if (*root == NULL) {
        node = malloc(sizeof(*node));
        if (node == NULL) {
            return 0;
        }
        node->data = value;
        node->left = NULL;
        node->right = NULL;
        *root = node;
        return 1;
    }

    if (value < (*root)->data) {
        return insert(&(*root)->left, value);
    }
    return insert(&(*root)->right, value);
}

static void inorder(const Node *root)
{
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

static void preorder(const Node *root)
{
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

static void postorder(const Node *root)
{
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

static void display_tree(const Node *root, int depth)
{
    if (root != NULL) {
        display_tree(root->right, depth + 1);
        for (int i = 0; i < depth; i++) {
            printf("    ");
        }
        printf("%d\n", root->data);
        display_tree(root->left, depth + 1);
    }
}

static void free_tree(Node *root)
{
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

int main(void)
{
    Node *root = NULL;
    int count;

    printf("Enter the number of elements: ");
    if (scanf("%d", &count) != 1 || count < 0) {
        fprintf(stderr, "The number of elements must be zero or greater.\n");
        return 1;
    }

    printf("Enter %d integer values:\n", count);
    for (int i = 0; i < count; i++) {
        int value;

        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Invalid input value.\n");
            free_tree(root);
            return 1;
        }
        if (!insert(&root, value)) {
            fprintf(stderr, "Unable to allocate memory for a tree node.\n");
            free_tree(root);
            return 1;
        }
    }

    printf("In-order traversal: ");
    inorder(root);
    printf("\nPre-order traversal: ");
    preorder(root);
    printf("\nPost-order traversal: ");
    postorder(root);

    printf("\n\nBinary search tree (right subtree is above):\n");
    if (root == NULL) {
        printf("(empty)\n");
    } else {
        display_tree(root, 0);
    }

    free_tree(root);
    return 0;
}
