%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"         /* Include ast.h here so ASTNode is known to Bison */

extern int yylex(void);
void yyerror(const char *s);
%}

/* Define the union for semantic values */
%union {
    int integer;      /* For NUMBER tokens */
    ASTNode *node;    /* For AST nodes (expressions) */
}

/* Declare tokens; NUMBER uses the 'integer' field from the union */
%token <integer> NUMBER
%token PLUS MINUS MULT DIV LPAREN RPAREN

/* Only 'expr' returns an ASTNode pointer */
%type <node> expr

/* Define operator precedence */
%left PLUS MINUS
%left MULT DIV

%%

program:
      /* empty */
    | program line
    ;

line:
      '\n'
    | expr '\n' {
          /* Generate the code for the expression and then free the AST */
          printf("Generated pseudo assembly code:\n");
          generate_code($1);
          free_ast($1);
      }
    ;

expr:
      NUMBER                { $$ = create_number_node($1); }
    | expr PLUS expr        { $$ = create_binop_node('+', $1, $3); }
    | expr MINUS expr       { $$ = create_binop_node('-', $1, $3); }
    | expr MULT expr        { $$ = create_binop_node('*', $1, $3); }
    | expr DIV expr         { $$ = create_binop_node('/', $1, $3); }
    | LPAREN expr RPAREN    { $$ = $2; }
    ;
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}
