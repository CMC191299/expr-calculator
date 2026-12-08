#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "stack.h"
int judge(char s);
double cal(double a,char op,double b);
void reduce(Stack *s1,CharStack *s2);
int main()
{
    Stack s1 = {{0}, -1};
    CharStack s2 = {"", -1};
    char line[100];
    fgets(line,100,stdin);
    line[strcspn(line,"\n")] = '\0';
    char *p_exp = line;
    int flag = 0;   //0表示压入数字，1表示压入字符
    while (*p_exp != '\0')
    {
        while (!flag)
        {
            push(strtod(p_exp,&p_exp),&s1);
            flag++;
        }
        while (flag && *p_exp != '\0')
        {
            if (s2.ctop == -1)
            {
                push_char(*p_exp++,&s2);
                flag--;
                continue;
            }
            while  (judge(peek(&s2)) >= judge(*p_exp))
            {
                reduce(&s1,&s2);
                push_char(*p_exp++,&s2);
                push(strtod(p_exp,&p_exp),&s1);
            }
            if (*p_exp != '\0')
            {
                push_char(*p_exp++, &s2);
                push(strtod(p_exp, &p_exp), &s1);
            }
        }
    }
  

    while (s2.ctop != -1)
        reduce(&s1, &s2);
 


    printf("%.10g\n",pop(&s1));
    return 0;
}
int judge(char s)
{
    if (s == '*' || s == '/')
        return 1;
    else if (s == '(')
        return -1;
    else if (s == '\0')
        return 2;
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
void reduce(Stack *s1,CharStack *s2)
{
    char c = pop_char(s2);
    double a = pop(s1);
    double b = pop(s1);
    push(cal(b,c,a),s1);
}