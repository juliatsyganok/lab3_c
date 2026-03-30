#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include "tree.h"

Node* createNumber(double value) {
    Node* node = malloc(sizeof(Node));
    node->op = 0;
    node->value = value;
    node->left = node->right = NULL;
    return node;
}

Node* createOp(char op, Node* left, Node* right) {
    Node* node = malloc(sizeof(Node));
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

int isNumber(Node* node) {
    return node->op == 0;
}

int priority(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(char* infix, char* postfix) {
    char stack[100];
    int top = -1, k = 0;

    for (int i = 0; infix[i]; i++) {
        char c = infix[i];

        if (c == ' ') continue;

        if (isdigit(c)) {
            while (isdigit(infix[i])) {
                postfix[k++] = infix[i++];
            }
            postfix[k++] = ' ';
            i--;
        }
        else if (c == '(') {
            stack[++top] = c;
        }
        else if (c == ')') {
            while (top >= 0 && stack[top] != '(') {
                postfix[k++] = stack[top--];
                postfix[k++] = ' ';
            }
            top--;
        }
        else {
            while (top >= 0 && priority(stack[top]) >= priority(c)) {
                postfix[k++] = stack[top--];
                postfix[k++] = ' ';
            }
            stack[++top] = c;
        }
    }

    while (top >= 0) {
        postfix[k++] = stack[top--];
        postfix[k++] = ' ';
    }
    postfix[k] = '\0';
}

Node* buildTreeFromPostfix(char* postfix) {
    Node* stack[100];
    int top = -1;

    for (int i = 0; postfix[i]; ) {
        if (postfix[i] == ' ') {
            i++;
            continue;
        }
        if (isdigit(postfix[i])) {
            double num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            stack[++top] = createNumber(num);
        }
        else {
            Node* right = stack[top--];
            Node* left = stack[top--];
            stack[++top] = createOp(postfix[i], left, right);
            i++;
        }
    }

    return stack[top];
}

Node* simplify(Node* node) {
    if (!node) return NULL;
    node->left = simplify(node->left);
    node->right = simplify(node->right);
    if (node->left && node->right &&
        isNumber(node->left) && isNumber(node->right)) {
        double a = node->left->value;
        double b = node->right->value;
        switch (node->op) {
            case '+': return createNumber(a + b);
            case '-': return createNumber(a - b);
            case '*': return createNumber(a * b);
            case '/': return createNumber(a / b);
            case '^': return createNumber(pow(a, b));
        }
    }
    return node;
}

void print(Node* node) {
    if (!node) return;
    if (isNumber(node)) {
        printf("%.0f", node->value);
    } else {
        printf("(");
        print(node->left);
        printf(" %c ", node->op);
        print(node->right);
        printf(")");
    }
}