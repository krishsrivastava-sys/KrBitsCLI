#include <stdio.h>
#include "krbits.h"
#include <string.h>

struct Student {
    char name[50];
    int marks;
};

int main() {
    printf("Welcome to the Tool!\n");
    struct Student s;
    strcpy(s.name, "Krish Srivastava");
    s.marks = 100;
    dump_bytes(&s, sizeof(s));
    return 0;
}