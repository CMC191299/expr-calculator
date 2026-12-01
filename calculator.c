#include <stdio.h>
int main()
{
    char sign;
    double num;
    double t;
    scanf("%lf", &num);
    while ((scanf("%c%lf", &sign, &t)) != EOF)
    {
        if (sign == '+')
            num = num + t;
        else if (sign == '-')
            num = num - t;
        else if (sign == '*')
            num = num * t;
        else if (sign == '/')
            num = num / t;
    }
    printf("%lf",num);
}