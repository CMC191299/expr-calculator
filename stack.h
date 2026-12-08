#pragma once
#include<assert.h>
typedef struct {
    double num[100];
    int top;
} Stack;
typedef struct {
    char sign[100];
    int ctop;
} CharStack;
void push (double v,Stack *s);
double pop (Stack *s);
void push_char (char v,CharStack *s);
char pop_char (CharStack *s);
char peek(CharStack *s);
