#include <stdio.h>
#include <string.h>

int main()
{
    char stack[20], ip[20], opt[10][10][2], ter[10];
    int i, j, k, n, top = 0, col, row;

    // Initialize arrays with null character '\0', not NULL
    for (i = 0; i < 20; i++)
    {
        stack[i] = '\0';
        ip[i] = '\0';
    }
    
    for (i = 0; i < 10; i++)
    {
        ter[i] = '\0';
        for (j = 0; j < 10; j++)
        {
            opt[i][j][0] = '\0';
            opt[i][j][1] = '\0';
        }
    }

    printf("Enter the no.of terminals: ");
    scanf("%d", &n);
    
    printf("\nEnter the terminals: ");
    scanf("%s", ter);  // No & for array name
    
    printf("\nEnter the table values:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("Enter the value for %c %c: ", ter[i], ter[j]);
            scanf("%s", opt[i][j]);  // No & for array
        }
    }

    printf("\n**** OPERATOR PRECEDENCE TABLE ****\n");
    printf("\t");
    for (i = 0; i < n; i++)
    {
        printf("%c\t", ter[i]);
    }
    printf("\n");
    
    for (i = 0; i < n; i++)
    {
        printf("%c\t", ter[i]);
        for (j = 0; j < n; j++)
        {
            printf("%c\t", opt[i][j][0]);
        }
        printf("\n");
    }

    stack[top] = '$';
    printf("\nEnter the input string: ");
    scanf("%s", ip);  // No & for array
    
    i = 0;
    printf("\nSTACK\t\t\tINPUT STRING\t\t\tACTION\n");
    printf("%s\t\t\t%s\t\t\t\n", stack, ip);

    while (i <= strlen(ip))
    {
        for (k = 0; k < n; k++)
        {
            if (stack[top] == ter[k])
                col = k;
            if (ip[i] == ter[k])
                row = k;
        }

        if ((stack[top] == '$') && (ip[i] == '$'))
        {
            printf("String is accepted\n");
            break;
        }
        else if ((opt[col][row][0] == '<') || (opt[col][row][0] == '='))
        {
            stack[++top] = opt[col][row][0];
            stack[++top] = ip[i];
            stack[top + 1] = '\0';  // Null terminate
            printf("Shift %c", ip[i]);
            i++;
        }
        else
        {
            if (opt[col][row][0] == '>')
            {
                while (stack[top] != '<')
                {
                    --top;
                }
                top = top - 1;
                printf("Reduce");
            }
            else
            {
                printf("\nString is not accepted");
                break;
            }
        }

        printf("\n");
        for (k = 0; k <= top; k++)
        {
            printf("%c", stack[k]);
        }
        printf("\t\t\t");
        for (k = i; k < strlen(ip); k++)
        {
            printf("%c", ip[k]);
        }
        printf("\t\t\t");
    }

    return 0;
}
