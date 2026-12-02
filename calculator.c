#include <stdio.h>
#include "stack.h"
int judge(CharStack *s,int idx);
int main()
{
    Stack s1 = {{0}, -1};
    CharStack s2 = {"", -1};
    double tnum;
    char tsign;

    scanf("%lf", &tnum);
    double result = 0;
    push(tnum, &s1); // [1] 0
    while ((scanf("%c%lf",&tsign,&tnum)) == 2)
    {
        push(tnum, &s1); // [1,2]  1   [1,2,3]
        push_char(tsign, &s2);  //"+" 0  "+-" 1

    }
    if (judge(&s2, s2.ctop) > judge(&s2, s2.ctop - 1))
    {
        if (s2.sign[s2.ctop] == '*')
            result = s1.num[s1.top - 1] * s1.num[s1.top] + result;
        else
            result = s1.num[s1.top - 1] / s1.num[s1.top] + result;
        if (s2.sign[s2.ctop - 1] == '+')
            result = s1.num[s1.top - 2] + result;
        else
            result = s1.num[s1.top - 2] - result;
    }
    else if (judge(&s2, s2.ctop) < judge(&s2, s2.ctop - 1))
    {
        
        if (s2.sign[s2.ctop - 1] == '*')
            result = s1.num[s1.top - 2] * s1.num[s1.top - 1] + result;
        else
            result = s1.num[s1.top - 2] / s1.num[s1.top - 1] + result;
        if (s2.sign[s2.ctop] == '+')
            result = result + s1.num[s1.top];
        else
            result = result - s1.num[s1.top];
    }
    else if (judge(&s2, s2.ctop) == judge(&s2, s2.ctop - 1))
    {
    
        if (s2.sign[s2.ctop-1] == '*')
            result = s1.num[s1.top - 2] * s1.num[s1.top - 1] + result;
        else if (s2.sign[s2.ctop-1] == '/')
            result = s1.num[s1.top - 2] / s1.num[s1.top - 1] + result;
        else if (s2.sign[s2.ctop-1] == '+')
            result = s1.num[s1.top - 2] + s1.num[s1.top - 1] + result;
        else if (s2.sign[s2.ctop-1] == '-')
            result = s1.num[s1.top - 2] -s1.num[s1.top - 1] + result;
        if (s2.sign[s2.ctop] == '*')
            result = result * s1.num[s1.top];
        else if (s2.sign[s2.ctop] == '/')
            result = result / s1.num[s1.top];
        else if (s2.sign[s2.ctop] == '+')
            result = result + s1.num[s1.top];
        else if (s2.sign[s2.ctop] == '-')
            result = result - s1.num[s1.top];



    }
    printf("%lf",result);
    return 0;
}
int judge(CharStack *s,int idx)
{
    if (s->sign[idx] == '*' || s->sign[idx] == '/')
        return 1;
    else
        return 0;
}