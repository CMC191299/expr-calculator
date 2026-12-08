#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "stack.h"
int judge(char s);
double cal(double a,char op,double b);
int main()
{
    Stack s1 = {{0}, -1};
    CharStack s2 = {"", -1};
    char line[100];
    fgets(line,100,stdin);
    line[strcspn(line,"\n")] = '\0';
    char *p_exp = line;
    char op ;
    double lf = 0,rh = 0;
    push(strtod(p_exp,&p_exp),&s1);
    push_char(*p_exp,&s2);
    p_exp++;
    push(strtod(p_exp,&p_exp),&s1);

    while (s2.ctop >= 0 && *p_exp != '\0')
    {
        if (judge(peek(&s2)) >= judge(*p_exp))
        {
            rh = pop(&s1);
            lf = pop(&s1);
            push(cal(lf, pop_char(&s2), rh), &s1);
            push_char(*p_exp,&s2);
            p_exp++;
            push(strtod(p_exp, &p_exp), &s1);
        }
        else
        {
            push_char(*p_exp,&s2);
            p_exp++;
            rh = strtod(p_exp, &p_exp);
            lf = pop(&s1);
            push(cal(lf, pop_char(&s2), rh), &s1);
        }
    }
    rh = pop(&s1);
    lf = pop(&s1);
    push(cal(lf,pop_char(&s2),rh),&s1);

    printf("%.10g",pop(&s1));
    return 0;
}
int judge(char s)
{
    if (s == '*' || s == '/')
        return 1;
    else
        return 0;
}
double cal(double a,char op,double b)
{
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    return a / b;
}