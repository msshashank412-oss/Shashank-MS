#include <stdio.h>
#include "lexer.h"

int main()
{
    char input[1000];

    printf("Enter C Statement:\n");
    fgets(input, sizeof(input), stdin);

    printf("\nTOKEN LIST\n");
    printf("-----------------\n");

    analyze(input);

    return 0;
}