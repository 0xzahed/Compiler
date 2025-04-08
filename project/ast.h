#ifndef AST_H
#define AST_H

typedef enum {
    AST_NUMBER,  // Numeric literal node.
    AST_BINOP    // Binary operator node.
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    int value;              // Used when type is AST_NUMBER.
    int op;                 // Operator character for AST_BINOP ('+', '-', '*' or '/').
    struct ASTNode *left;   // Left child.
    struct ASTNode *right;  // Right child.
} ASTNode;

// Function declarations.
ASTNode* create_number_node(int value);
ASTNode* create_binop_node(int op, ASTNode* left, ASTNode* right);
void generate_code(ASTNode* node);
void free_ast(ASTNode* node);

#endif  // AST_H
