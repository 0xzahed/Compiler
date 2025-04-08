#include <stdio.h>
#include "compiler.tab.h"

int main(void) {
    printf("Enter an arithmetic expression (Ctrl+D to exit):\n");
    yyparse();
    return 0;
}
