#ifndef TREE_H
#define TREE_H

typedef struct Node {
    char op;
    double value;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNumber(double value);
Node* createOp(char op, Node* left, Node* right);
int isNumber(Node* node);

void infixToPostfix(char* infix, char* postfix);
Node* buildTreeFromPostfix(char* postfix);
Node* simplify(Node* node);
void print(Node* node);

#endif