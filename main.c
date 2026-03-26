#include <stdlib.h>
#include <stdio.h>
#include "smalloc.h"

int main() {
    
    char *a = malloc(42);
    char *b = malloc(50);
    char *c = malloc(60);
    
    
    free(a);
    free(c);
    
    return 0;
    
}

