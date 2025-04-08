%{
#include "compiler.tab.h"
#include <stdio.h>
#include <stdlib.h>
%}

digit   [0-9]
number  {digit}+

%%
{number}   { yylval.integer = atoi(yytext); return NUMBER; }
"+"        { return PLUS; }
"-"        { return MINUS; }
"*"        { return MULT; }
"/"        { return DIV; }
"("        { return LPAREN; }
")"        { return RPAREN; }
\n         { return '\n'; }
[ \t]+     { /* Ignore whitespace */ }
.          { printf("Invalid character: %s\n", yytext); exit(1); }
%%

int yywrap(void) {
    return 1;
}
