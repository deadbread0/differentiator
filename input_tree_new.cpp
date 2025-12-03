#include <stdio.h>
#include <stdlib.h>
int GetG(char* s, int* pos);
int GetN(char* s, int* pos);
int GetE(char* s, int* pos);
int GetT(char* s, int* pos);
int GetP(char* s, int* pos);
int GetM(char* s, int* pos);

void SyntaxError();

int main()
{
    char s[10] = {};
    int pos = 0;
    scanf("%s", s);
    printf("%d", GetG(s, &pos));
}

int GetG(char* s, int* pos)
{
    int val = GetE(s, pos);
    // printf("g:%c\n", s[*pos]);

    if (s[*pos] != '$')
        SyntaxError();
    (*pos)++;
    return val;
}

int GetN(char* s, int* pos)
{
    int val = 0;
    // printf("n:%c\n", s[*pos]);

    if ('0' >= s[*pos] && s[*pos] >= '9')
        SyntaxError();

    while ('0' <= s[*pos] && s[*pos] <= '9')
    {
        val = val * 10 + s[*pos] - '0';
        (*pos)++;
    }

    return val;
}

int GetE(char* s, int* pos)
{
    int val = GetT(s, pos);
    while (s[*pos] == '+' || s[*pos] == '-')
    {
        int prev_pos = *pos;
        (*pos)++;
        int val2 = GetT(s, pos);
        if (s[prev_pos] == '+')
            val+=val2;
        else
            val-=val2;
    }
    return val;
}

int GetT(char* s, int* pos)
{
    int val = GetP(s, pos);
    while (s[*pos] == '*' || s[*pos] == '/')
    {
        int prev_pos = *pos;
        (*pos)++;
        int val2 = GetP(s, pos);
        if (s[prev_pos] == '*')
            val*=val2;
        else
            val/=val2;
    }
    return val;
}

int GetP(char* s, int* pos)
{
    if (s[*pos] == '(')
    {
        (*pos)++;
        int val = GetE(s, pos);
        (*pos)++;
        return val;
    }

    else
        return GetM(s, pos);
}

int GetM(char* s, int* pos)
{
    if (s[*pos] == '-')
    {
        (*pos)++;
        int val = GetN(s, pos);
        return val * (-1);
    }

    else
        return GetN(s, pos);
}

void SyntaxError()
{
    printf("syntax error\n");
    exit(1);
}