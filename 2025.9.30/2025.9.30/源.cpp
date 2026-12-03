#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct bracketnode
{
	char type;
	int line;//所在行
	int column;//所在列
	bracketnode* next;
}bracketnode;

typedef struct
{
	int line;
	int column;
	int in_string;
	int in_line_comment;
	int in_block_comment;
	char prev_char;
}ParseState;

bracketnode* createnode(char type, int line, int column)
{
	bracketnode* node = (bracketnode*)malloc(sizeof(bracketnode));
	if (!node)
	{
		fprintf(stderr, "内存分配失败！\n");
		exit(1);
	}
	node->type = type;
	node->line = line;
	node->column = column;
	node->next = NULL;
	return node;
}

void push(bracketnode** top, char type, int line, int columm)
{
	bracketnode* node = createnode(type, line, columm);
	node->next = *top;
	*top = node;
}

bracketnode* pop(bracketnode** top)
{
	if (*top == NULL) return NULL;
	bracketnode* temp = *top;
	*top = (*top)->next;
	return temp;
}

void freeStack(bracketnode** top)
{
	while (*top)
	{
		bracketnode* temp = *top;
		*top = (*top)->next;
		free(temp);
	}
}

int getfilename(int argc, char* argv[], char* filename)
{
	if (argc > 1)
	{
		strncpy(filename, argv[1], sizeof(filename) - 1);
		filename[sizeof(filename) - 1] = '\0';
		return 1;
	}
	else
	{
		printf("请输入要检查的c\c++文件名:");
		if (scanf("%255s", filename) != 1)
		{
			fprintf(stderr, "输入错误\n");
			return 0;
		}
		return 1;
	}
}

int ismatching(char open, char close)
{
	return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}

void initParseState(ParseState* state)
{
	state->line = 1;
	state->column = 0;
	state->in_string = 0;
	state->in_line_comment = 0;
	state->in_block_comment = 0;
	state->prev_char = '\0';
}

void updateState(ParseState* state, char current)
{
	if (!state->in_string && !state->in_line_comment && !state->in_block_comment)
	{
		if (state->prev_char == '/' && current == '*')
		{
			state->in_block_comment = 1;
			state->prev_char = '\0';
			return;
		}
		else if (state->prev_char == '/' && current == '/')
		{
			state->in_line_comment = 1;
			state->prev_char = '\0';
			return;
		}
		else if (current == '"' || current == '\'')
		{
			state->in_string = (current == '"') ? 1 : 2;
		}
	}
	else if (state->in_block_comment && state->prev_char == '*' && current == '/')
	{
		state->in_block_comment = 0;
		state->prev_char = '\0';
		return;
	}
	else if (state->in_string && current == (state->in_string == 1 ? '"':'\'') && state->prev_char != '\\')
	{
		state->in_string = 0;
	}
	if (current == '\\' && state->in_string)
	{
		state->prev_char = current;
		return;
	}
}

void processbracket(bracketnode** stack, char current, ParseState* state, int* error_count)
{
	if (current == '(' || current == '[' || current == '{')
		push(stack, current, state->line, state->column);
	else
	{
		bracketnode* top = pop(stack);
		if (!top)
		{
			printf("错误: 第%d行，第%d列 - 多余的闭括号 '%c'\n", state->line, state->column, current);
			(*error_count)++;
		}
		else if (!ismatching(top->type, current))
		{
			printf("错误: 第%d行，第%d列 - 闭括号 '%c' 与第%d行第%d列的 '%c' 不匹配\n", state->line, state->column, current, top->line, top->column, top->type);
			(*error_count)++;
			free(top);
		}
		else free(top);
	}
}

void check(bracketnode** stack, int* error_count)
{
	while (*stack != NULL)
	{
		bracketnode* node = pop(stack);
		printf("错误: 第%d行，第%d列 - 未匹配的开括号 '%c'\n",node->line, node->column, node->type);
		(*error_count)++;
		free(node);
	}
}

void printfresult(int error_count)
{
	if(error_count==0)
		printf("\n检查完成: 所有括号均正确配对\n");
	else
		printf("\n检查完成: 共发现 %d 处括号匹配错误\n", error_count);
}

int main(int argc, char* argv[])
{
	char filename[256];
	bracketnode* stack = NULL;
	ParseState state;
	int error_count = 0;

	if (!getfilename(argc, argv, filename))
		return 1;
	FILE* file = fopen(filename, "r");
	if (!file) {
		printf("打开文件失败!\n");
		return 1;
	}
	initParseState(&state);
	printf("正在检查文件: %s\n\n", filename);

	int c;
	while ((c = fgetc(file)) != EOF) {
		state.column++;
		char current = (char)c;

		// 处理换行
		if (current == '\n') {
			state.line++;
			state.column = 0;
			state.in_line_comment = 0;  // 行注释随换行结束
			state.prev_char = '\0';
			continue;
		}

		updateState(&state, current);
		if (!state.in_string && !state.in_line_comment && !state.in_block_comment) {
			if (current == '(' || current == '[' || current == '{' ||
				current == ')' || current == ']' || current == '}') {
				processbracket(&stack, current, &state, &error_count);
			}
		}

		state.prev_char = current;
	}
	check(&stack, &error_count);
	printfresult(error_count);
	freeStack(&stack);
	fclose(file);
	return error_count == 0 ? 0 : 1;
}