#include <stdio.h>
#include <string.h>
#include "tree.h"

int main() {
    char infix[100];
    char postfix[100];

    printf("Введите выражение: ");

    fgets(infix, 100, stdin);
    infix[strcspn(infix, "\n")] = 0;
    infixToPostfix(infix, postfix);

    printf("Преобразовали: %s\n", postfix);
    Node* tree = buildTreeFromPostfix(postfix);

    printf("Исходное дерево: ");
    print(tree);
    tree = simplify(tree);
    printf("\nПосле упрощения: ");
    print(tree);
    printf("\n");

    return 0;
}