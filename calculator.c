#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "stack.h"

enum{
    OK = 0,
    ERR_EMPTY,ERR_DIV0,ERR_NO_NUM,ERR_NO_SIGN,
    ERR_PAREN_OPEN,ERR_PAREN_EXTRA,ERR_DEPTH,ERR_TOO_LONG
};
static void report(int err);
int judge(char s);
double cal(double a,char op,double b);
int reduce(Stack *s1,CharStack *s2);
int meet(Stack *s1,CharStack* s2,char **p);
int main()
{
    int err = OK;
    Stack s1 = {{0}, -1};
    CharStack s2 = {"", -1};
    char line[100];
 

    if(fgets(line,100,stdin) == NULL || line[0] == '\n') 
    {
        err = ERR_EMPTY;
        report(err);
        return 1;
    }
    if (strchr(line, '\n') == NULL && !feof(stdin))
    {
        report(ERR_TOO_LONG);
        return 1;
    }
    int depth = 0;
    for (const char *q = line;*q != '\0';q++)
    {
        if (*q == '(' )
        {
            if (++depth > 35)
            {
                report(ERR_DEPTH);
                return 1;
            }
                

        }
        else if (*q == ')')
        {
            if (--depth < 0)
            {
                report(ERR_PAREN_EXTRA);
                return 1;
            }
        }
    }
    if (depth != 0) {report(ERR_PAREN_OPEN);return 1;}

    line[strcspn(line,"\n")] = '\0';
    char *p_exp = line;

    int flag = 0;   //0表示压入数字，1表示压入字符
    while (err == OK && *p_exp != '\0')
    {
        while (err == OK && !flag)
        {
            err = meet(&s1,&s2,&p_exp);
            if (err != OK) break;
            flag++;
        }
        while (err == OK && flag && *p_exp != '\0')
        {
            if (*p_exp != '+' && *p_exp != '-' && *p_exp != '*' && *p_exp != '/' && *p_exp != ')')
            {
                err = ERR_NO_SIGN;
                break;
            }
            if (*p_exp == ')')
            {
                while (err == OK && peek(&s2) != '(')
                {
                    err = reduce(&s1,&s2);
                    if (err != OK ) break;
                }
                pop_char(&s2);
                p_exp++;
                continue;
            }

            if (s2.ctop == -1 || peek(&s2) == '(' )
            {
                push_char(*p_exp++,&s2);
                flag--;
                continue;
            }


            while  (err == OK && s2.ctop != -1 && judge(peek(&s2)) >= judge(*p_exp) && peek(&s2) != '(')
            {
                err = reduce(&s1,&s2);
                if (err != OK ) break;
    
            }
            if (err == OK && *p_exp != '\0')
            {
                push_char(*p_exp++, &s2);
                err = meet(&s1,&s2,&p_exp);
                if (err != OK ) break;
            }
        }
        if(err == OK && flag == 0 && *p_exp == '\0')
        {
            err = ERR_NO_NUM;
            break;
        }
    }
  

    while (err == OK && s2.ctop != -1)
    {
        err = reduce(&s1, &s2);
        if (err != OK ) break;
    }
    if (err != OK) {report(err); return 1;}

    printf("%.10g\n",pop(&s1));
    return 0;
}
int judge(char s)
{
    if (s == '*' || s == '/')
        return 1;
    else if (s == '(')
        return 3;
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
int reduce(Stack *s1,CharStack *s2)
{
    char c = pop_char(s2);
    double a = pop(s1);
    double b = pop(s1);
    if (c == '/' && a == 0) return ERR_DIV0;
    push(cal(b,c,a),s1);
    return OK;
}
int meet(Stack *s1,CharStack* s2,char **p)
{
    while (**p == '(')
        push_char(*(*p)++,s2);
    char *start = *p;
    char *end = *p;
    double v = strtod(*p,&end);
    if (end == start) return ERR_NO_NUM;
  

    *p = end;
    push(v,s1);
    return OK;
}
static void report(int err)
{
    static const char *msg[] = {
    "","empty expression","divisor cannot be zero",
    "expected a number","missing operator","unclosed '('",
    "extra ')'","parentheses too deep" , "input too long" 
    };
    fprintf(stderr,"Error:%s\n",msg[err]);
}