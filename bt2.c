#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *left, *right;
}Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int value) {
    if(root == NULL) return createNode(value);
    if (value < root->data) {
        root->left = insert(root->left, value);
    }else if (value > root->data) {
        root->right = insert(root->right, value);
    }
    return root;
}

Node* findMin(Node* root) {
    while (root && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

Node* delete(Node* root, int value) {
    if (root == NULL) return root;
    if (value < root->data) {
        root->left = delete(root->left, value);
    }else if (value > root->data) {
        root->right = delete(root->right, value);
    }else {
        if(root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }else if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        }else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = delete(root->right, temp->data);
    }
    return root;
}

void inorder(Node* root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%d", root->data);
        inorder(root->right);
    }
}

int countLeaves(Node* root) {
    if(root == NULL) return 0;
    if(root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int height(Node* root) {
    if (root == NULL) return 0;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

void freeTree(Node* root) {
    if (root != NULL) {
        free(root->left);
        free(root->right);
        free(root);
    }
}

int main () {
    Node* root = NULL;
    int choice, x;
    do
    {
        printf("Binary Search Tree Manager\n");
        printf("1. Them gia tri\n");
        printf("2. Xoa gia tri\n");
        printf("3. Duyet gia tri\n");
        printf("4. Dem la\n");
        printf("5. Chieu cao\n");
        printf("6. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
            printf("Nhap gia tri can them: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;
        case 2:
            printf("Nhap gia tri can xoa: ");
            scanf("%d", &x);
            root = delete(root, x);
            break;
        case 3:
            inorder(root);
            printf("\n");
            break;
        case 4:
            printf("So luong la: %d\n", countLeaves(root));
            break;
        case 5:
            printf("Chieu cao cay: %d\n", height(root));
            break;
        case 6:
            free(root);
            printf("Ban da thoat chuong trinh\n");
            break;
        default:
            break;
        }
    } while (choice != 6);
    
}