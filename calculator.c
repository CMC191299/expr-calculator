#include <stdio.h>
#include "stack.h"
int judge(CharStack *s,int idx);
int main()
{
    Stack s1 = {{0}, -1};
    CharStack s2 = {"", -1};
    double tnum = 0;
    char tsign;

    scanf("%lf", &tnum);
    double result = 0;
    push(tnum, &s1); 
    double temp;
    while ((scanf("%c%lf",&tsign,&tnum)) == 2)
    {
        push(tnum, &s1); 
        push_char(tsign, &s2);  
        if (judge(&s2,s2.ctop) == 1)
        {
            if (s2.sign[s2.ctop] == '*') 
                temp = pop(&s1) * pop(&s1);
            else
            {
                temp = pop(&s1);
                if (temp == 0)
                {
                    printf("Error: division by zero\n");
                    return 0;
                }
                temp = pop(&s1) / temp;
            } 
            pop_char(&s2);
            push(temp,&s1);           
        }
    }
    int count = s2.ctop;
    int i = 0;
    for (i = 0;i <= count;i++)
    {
        tsign = pop_char(&s2);
        if (tsign == '+')
        {
            tnum = pop(&s1) + pop(&s1);
            push(tnum,&s1);
        }
        else
        {
            temp = pop(&s1);
            temp = pop(&s1) - temp;
            push(temp,&s1);
        }
    }
    printf("%.10glf",pop(&s1));
    return 0;
}
int judge(CharStack *s,int idx)
{
    if (s->sign[idx] == '*' || s->sign[idx] == '/')
        return 1;
    else
        return 0;
}