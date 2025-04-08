#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

// Create a node for a number literal.
ASTNode* create_number_node(int value) {
    ASTNode* node = malloc(sizeof(ASTNode));
    if (!node) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    node->type = AST_NUMBER;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Create a node for a binary operator.
ASTNode* create_binop_node(int op, ASTNode* left, ASTNode* right) {
    ASTNode* node = malloc(sizeof(ASTNode));
    if (!node) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    node->type = AST_BINOP;
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

// Generate pseudo assembly code using a simple stack-machine model.
void generate_code(ASTNode* node) {
    if (node == NULL)
        return;
    if (node->type == AST_NUMBER) {
        printf("PUSH %d\n", node->value);
        return;
    }
    // Recursively generate code for left and right subtrees.
    generate_code(node->left);
    generate_code(node->right);
    
    // Emit the operator instruction.
    switch (node->op) {
        case '+':  printf("ADD\n"); break;
        case '-':  printf("SUB\n"); break;
        case '*':  printf("MUL\n"); break;
        case '/':  printf("DIV\n"); break;
        default:
            fprintf(stderr, "Unknown operator: %d\n", node->op);
            exit(EXIT_FAILURE);
    }
}

// Recursively free AST nodes.
void free_ast(ASTNode* node) {
    if (!node)
        return;
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}
