#include"stack.h"
#include<assert.h>
void push (double v,Stack *s)
{
    assert(s->top < 98 && "filled stack");
    s->top++;
    s->num[s->top] = v;

}

double pop (Stack *s)
{
    assert(s->top >-1 && "empty stack");
    double v = s->num[s->top];
    s->top--;
    return v;
}
void push_char (char v,CharStack *s)
{
    assert(s->ctop < 98 && "filled stack");
    s->ctop++;
    s->sign[s->ctop] = v;

}
char pop_char (CharStack *s)
{
    assert(s->ctop >-1 && "empty stack");
    char v = s->sign[s->ctop];
    s->ctop--;
    return v;
}
char peek(CharStack *s)
{
    assert(s->ctop > -1);
    return s->sign[s->ctop];
}