#include <stdio.h>
#include <stdlib.h>


typedef struct Node{
    int data;
    struct Node* right;
    struct Node* left;

}Node;


Node* creatNode(int value){
    Node* newNode = (Node*)malloc(sizeof(Node));

    if(newNode == NULL){
        printf("Ошибка выделения памяти");
        return NULL;
    }

    newNode->data = value;
    newNode->right = NULL;
    newNode->left = NULL;
    return newNode;
}


Node* insert(Node* root, int value){
    if (root == NULL){
        return creatNode(value);
    }
    if (value < root->data){
        root->left = insert(root->left, value);
    }
    else if (value > root->data){
        root->right = insert(root->right, value);
    }
    else {
        printf("Значение %d уже есть\n", value);
    }
    return root;
}


void printTree(Node* root, int level){
    if (root == NULL){
        return;
    }

    printTree(root->right, level + 1);

    for (int i=0; i < level; i++){
        printf("    ");
    }

    printf("%d\n", root->data);

    printTree(root->left, level + 1);
}


void freeTree(Node* root){
    if (root == NULL){
        return;
    }

    freeTree(root->left);
    freeTree(root->right);

    free(root);

}


void findMinLeaf(Node* root, int depth, int* minDepth, int* minValue) {
    if (root == NULL) {
        return;
    }
    
    if (root->left == NULL && root->right == NULL) {
        if (depth < *minDepth) {
            *minDepth = depth;
            *minValue = root->data;
        }
        return;
    }
    
    findMinLeaf(root->left, depth + 1, minDepth, minValue);
    findMinLeaf(root->right, depth + 1, minDepth, minValue);
}


int findMinDepthLeaf(Node* root) {
    if (root == NULL) {
        printf("Дерево пустое\n");
        return -1;
    }
    
    int minDepth = 999999;
    int minValue = -1;
    
    findMinLeaf(root, 0, &minDepth, &minValue);
    
    return minValue;
}


int menu() {
    int choice;
    printf("\n1. Добавить узел\n");
    printf("2. Визуализировать\n");
    printf("3. Найти лист минимальной глубины\n");
    printf("4. Удалить дерево\n");
    printf("5. Выход\n");
    printf("Выбор: ");
    scanf("%d", &choice);
    return choice;
}


int main() {
    Node* root = NULL;
    int choice, value;
    
    while (1) {
        choice = menu();
        
        switch (choice) {
            case 1:
                printf("Введите значение: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;
            case 2:
                printTree(root, 0);
                break;
            case 3:
                if (root == NULL) {
                    printf("Дерево пустое\n");
                } else {
                    int result = findMinDepthLeaf(root);
                    printf("Лист минимальной глубины: %d\n", result);
                }
                break;
            case 4:
                freeTree(root);
                root = NULL;
                printf("Дерево удалено\n");
                break;
            case 5:
                freeTree(root);
                printf("Выход...\n");
                return 0;
            default:
                printf("Неверный выбор\n");
        }
    }
}