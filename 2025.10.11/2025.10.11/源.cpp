#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

typedef struct
{
	char* data;
	int top;
	int capacity;
}opstack;

typedef struct
{
	int* data;
	int top;
	int capacity;
}numstack;

char precedence[7][7] = {
    {'>', '>', '<', '<', '<', '>', '>'},  // +
    {'>', '>', '<', '<', '<', '>', '>'},  // -
    {'>', '>', '>', '>', '<', '>', '>'},  // *
    {'>', '>', '>', '>', '<', '>', '>'},  // /
    {'<', '<', '<', '<', '<', '=', ' '},  // (
    {'>', '>', '>', '>', ' ', '>', '>'},  // )
    {'<', '<', '<', '<', '<', ' ', '='}   // #
};

int f[7];
int g[7];

char operators[7] = { '+','-','*','/','(',')','#' };

opstack* createopstack(int initialcapacity)
{
    opstack* stack = (opstack*)malloc(sizeof(opstack));
    if (!stack)
        return 0;
    stack->data = (char*)malloc(initialcapacity*sizeof(char));
    if (!stack->data)
    {
        free(stack);
        return 0;
    }
    stack->top = -1;
    stack->capacity = initialcapacity;
    return stack;
}

numstack* createnumstack(int initialcapacity)
{
    numstack* stack = (numstack*)malloc(sizeof(numstack));
    if (!stack)
        return 0;
    stack->data = (int*)malloc(initialcapacity * sizeof(int));
    if (!stack->data)
    {
        free(stack);
        return 0;
    }
    stack->top = -1;
    stack->capacity = initialcapacity;
    return stack;
}

int resizeofopstack(opstack* stack, int newcapacity)
{
    char* newdata = (char*)realloc(stack->data, newcapacity * sizeof(char));
    if (!newdata)
        return 0;
    stack->data = newdata;
    stack->capacity = newcapacity;
    return 1;
}

int resizeofnumstack(numstack* stack, int newcapacity)
{
    int* newdata = (int*)realloc(stack->data, newcapacity * sizeof(int));
    if (!newdata)
        return 0;
    stack->data = newdata;
    stack->capacity = newcapacity;
    return 1;
}

void pushop(opstack* stack, char op)
{
    if (stack->top >= stack->capacity - 1)
        if (!resizeofopstack(stack, stack->capacity * 2))
        {
            printf("错误：运算符栈内存分配失败\n");
            exit(1);
        }
    stack->data[++stack->top] = op;
}

char popop(opstack* stack)
{
    if (stack->top>=0)
        return stack->data[stack->top--];
    return '#';
}

char gettopop(opstack* stack)
{
    if (stack->top >= 0)
        return stack->data[stack->top];
    return '#';
}

void pushnum(numstack* stack, int num)
{
    if(stack->top>=stack->capacity-1)
        if (!resizeofnumstack(stack, stack->capacity * 2))
        {
            printf("错误：运算数栈内存分配失败\n");
            exit(1);
        }
    stack->data[++stack->top] = num;
}

int popnum(numstack* stack)
{
    if (stack->top >= 0)
        return stack->data[stack->top--];
    return 0;
}

void freeopstack(opstack* stack) {
    if (stack) {
        free(stack->data);
        free(stack);
    }
}

void freenumstack(numstack* stack) {
    if (stack) {
        free(stack->data);
        free(stack);
    }
}

int getopindex(char op)
{
    switch (op)
    {
        case'+':return 0;
        case'-':return 1;
        case'*':return 2;
        case'/':return 3;
        case'(':return 4;
        case')':return 5;
        case'#':return 6;
        default:return -1;
    }
}

//char compare(char op1, char op2)
//{
//    int i = getopindex(op1);
//    int j = getopindex(op2);
//    if (i == -1 || j == -1)
//        return ' ';
//    return precedence[i][j];
//}

char compare_using_funtions(char op1, char op2)
{
    int i = getopindex(op1);
    int j = getopindex(op2);
    if (i == -1 || j == -1)
        return ' ';
    if (f[i] < g[i])
        return '<';
    else if (f[i] == g[i])
        return '=';
    else
        return '>';
}

void calculate_precedence_functions()
{
    int n = 7;
    int changed;
    int max_iterations = 100;
    int iteration = 0;
    for (int i = 0; i < n; i++)
    {
        f[i] = 1;
        g[i] = 1;
    }
    printf("开始计算优先函数...\n");
    printf("迭代过程:\n");
    do
    {
        changed = 0;
        iteration++;
        printf("第%d次迭代: ", iteration);
        for(int i=0;i<n;i++)
            printf("f(%c)=%d g(%c)=%d ", operators[i], f[i], operators[i], g[i]);
        printf("\n");
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)
                if (precedence[i][j] == '>' && f[i] <= g[j])
                {
                    f[i] = g[i] + 1;
                    changed = 1;
                }
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)
                if (precedence[i][j] == '<' && f[i] >= g[i])
                {
                    g[i] = f[i] + 1;
                    changed = 1;
                }
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)
                if (precedence[i][j] == '=' && f[i] != g[i])
                {
                    if (f[i] < g[i])
                        f[i] = g[i];
                    else
                        g[i] = f[i];
                    changed = 1;
                }
        for(int i=0;i<n;i++)
            if (f[i] > 2 * n || g[i] > 2 * n)
            {
                printf("不存在算符优先函数\n");
                exit(1);
            }
        if (iteration > max_iterations)
        {
            printf("错误：迭代次数超过限制\n");
            exit(1);
        }
    } while (changed);
    printf("\n最终优先函数:\n");
    for(int i=0;i<n;i++)
        printf("f(%c) = %d, g(%c) = %d\n", operators[i], f[i], operators[i], g[i]);
    printf("\n");
}

int calculate(int a, int b, char op)
{
    switch (op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
          if (b == 0) {
              printf("错误：除数为零\n");
             exit(1);
           }
           return a / b;
       default: return 0;
    }
}

void print(opstack* ostack, numstack* nstack, char currentchar, const char* operation)
{
    printf("运算符栈: ");
    for (int i = 0; i <= ostack->top; i++)
        printf("%c", ostack->data[i]);
    printf("\t");
    printf("运算数栈: ");
    for (int i = 0; i <= nstack->top; i++)
        printf("%d", nstack->data[i]);
    printf("\t");
    printf("当前字符: %c\t", currentchar);
    printf("操作: %s\n", operation);
}

char* extract(const char* input)
{
    int len = strlen(input);
    if (len < 3 || input[0] != '#' || input[len - 1] != '#')
    {
        printf("输入格式错误\n");
        return 0;
    }
    char* expression = (char*) malloc(len * sizeof(char));
    if (!expression)
    {
        printf("内存分配失败！\n");
        return 0;
    }
    strncpy(expression, input + 1, len - 2);
    expression[len - 2] = '\0';
    return expression;
}

int evaluate(const char* input)
{
    char* expression = extract(input);
    if (!expression)
        return -1;
    opstack* ostack = createopstack(10);
    numstack* nstack = createnumstack(10);
    if (!ostack || !nstack)
    {
        printf("内存分配失败！\n");
        free(expression);
        return -1;
    }
    int exprlen = strlen(expression);
    char* expr = (char*)malloc((exprlen + 2) * sizeof(char));
    if (!expr)
    {
        printf("内存分配失败！\n");
        freeopstack(ostack);
        freenumstack(nstack);
        free(expression);
        return -1;
    }
    strcpy(expr, expression);
    strcat(expr, "#");
    pushop(ostack, '#');
    int i = 0;
    char currentchar = expr[i];
    printf("\n=== 开始计算表达式: %s ===\n", expression);
    printf("输入格式: #%s#\n", expression);
    printf("步骤\t运算符栈\t运算数栈\t当前字符\t操作\n");
    printf("----------------------------------------------------------------\n");
    int step = 0;
    while (currentchar != '#' || gettopop(ostack) != '#')
    {
        step++;
        printf("%d\t", step);
        if (isdigit(currentchar))
        {
            /*char* numstr = (char*)malloc((exprlen + 1) * sizeof(char));
            if (!numstr)
            {
                printf("数字缓冲区分配失败！\n");
                break;
            }
            int j = 0;
            while (isdigit(expr [i] ))
            {
                numstr[j++] = expr[i++];
            }
            numstr[j] = '\0';
            int num = atoi(numstr);
            free(numstr);*/
            int num = 0;
            while (isdigit(expr[i]))
            {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            pushnum(nstack, num);
            print(ostack, nstack, currentchar, "数字入栈");
            currentchar = expr[i];
        }
        else if (currentchar == ' ')
        {
            i++;
            currentchar = expr[i];
            continue;
        }
        else
        {
            char topop = gettopop(ostack);
            char relation = compare_using_funtions(topop, currentchar);
            if (relation == '<')
            {
                pushop(ostack, currentchar);
                print(ostack, nstack, currentchar, "运算符入栈");
                i++;
                currentchar = expr[i];
            }
            else if (relation == '=')
            {
                popop(ostack);
                print(ostack, nstack, currentchar, "脱括号");
                i++;
                currentchar = expr[i];
            }
            else if (relation == '>')
            {
                char op = popop(ostack);
                int b = popnum(nstack);
                int a = popnum(nstack);
                int result = calculate(a, b, op);
                pushnum(nstack, result);
                char* operation = (char*)malloc(50 * sizeof(char));
                if (operation)
                {
                    sprintf(operation, "计算: %d %c %d = %d", a, op, b, result);
                    print(ostack, nstack, currentchar, operation);
                    free(operation);
                }
                else
                    print(ostack, nstack, currentchar, "计算操作");
            }
            else
            {
                printf("表达式语法错误!\n");
                break;
            }
        }
    }
    int finalresult = popnum(nstack);
    printf("\n最终结果: %d\n", finalresult);
    printf("=== 计算结束 ===\n\n");
    free(expr);
    freeopstack(ostack);
    freenumstack(nstack);
    free(expression);
    return finalresult;
}

char* readInput() {
    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return NULL;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }

    char* input = (char*)malloc((len + 1) * sizeof(char));
    if (input) {
        strcpy(input, buffer);
    }
    return input;
}

int main()
{
    printf("=== 支持#表达式#格式的算符优先表达式求值程序 ===\n");
    printf("请输入表达式（格式：#表达式#，输入q退出）:");
    while (1)
    {
        char* input = readInput();
        if (!input)
        {
            free(input);
            break;
        }
        if (strcmp(input, "q") == 0 || strcmp(input, "quit") == 0)
        {
            free(input);
            break;
        }
        if (strlen(input) > 0)
        {
            if (input[0] == '#' && input[strlen(input) - 1] == '#')
                evaluate(input);
            else
            {
                printf("错误：输入格式应为 #表达式#\n");
            }
        }
        free(input);
    }
    printf("程序结束，感谢使用！\n");
    return 0;
}