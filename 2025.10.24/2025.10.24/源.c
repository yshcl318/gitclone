#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

typedef struct linenode
{
	int line;
	struct linenode* next;
}linenode;

typedef struct
{
	char* word;
	int count;
	linenode* line;
}wordstat;

const char* keywords[] = {
	"auto", "break", "case", "char", "const", "continue", "default", "do",
	"double", "else", "enum", "extern", "float", "for", "goto", "if",
	"int", "long", "register", "return", "short", "signed", "sizeof", "static",
	"struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};

const int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

linenode* createlinenode(int line)
{
	linenode* node = (linenode*)malloc(sizeof(linenode));
	if (node)
	{
		node->line = line;
		node->next = NULL;
	}
	return node;
}

int lineexists(linenode* head, int line)
{
	while (head)
	{
		if (head->line == line)
			return 1;
		head = head->next;
	}
	return 0;
}

void addline(linenode** head, int line)
{
	if (!*head)
	{
		*head = createlinenode(line);
		return;
	}
	if (lineexists(*head, line))
		return;
	linenode* current = *head;
	while (current->next)
	{
		current = current->next;
	}
	current->next = createlinenode(line);
}

void initwordstats(wordstat* stats)
{
	for (int i = 0; i < keyword_count; i++)
	{
		stats[i].word = (char*)keywords[i];
		stats[i].count = 0;
		stats[i].line = NULL;
	}
}

int findwordindex(wordstat* stats, const char* word)
{
	for (int i = 0; i < keyword_count; i++)
		if (strcmp(stats[i].word, word) == 0)
			return i;
	return -1;
}

void cleanword(char* dest, const char* src)
{
	int i = 0, j = 0;
	while (src[i])
	{
		if (isalpha((unsigned char)src[i]))
			dest[j++] = tolower(src[i]);
		i++;
	}
	dest[j] = '\0';
}

void processline(wordstat* stats, char* Line, int line)
{
	char* token;
	char cleaned_word[100];
	const char* delimiters = " \t\n.,;:()[]{}'\"";

	token = strtok(Line, delimiters);
	while (token != NULL)
	{
		cleanword(cleaned_word, token);
		int index = findwordindex(stats, cleaned_word);
		if (index != -1)
		{
			stats[index].count++;
			addline(&stats[index].line, line);
		}
		token = strtok(NULL, delimiters);
	}
}

void print(wordstat* stats)
{
	printf("单词统计结果:\n");
	printf("========================================\n");
	for (int i = 0; i < keyword_count; i++) {
		if (stats[i].count > 0) {
			printf("单词: %-10s 出现次数: %d\n",
				stats[i].word, stats[i].count);
			printf("出现行号: ");

			linenode* current = stats[i].line;
			while (current) {
				printf("%d", current->line);
				if (current->next) printf(", ");
				current = current->next;
			}
			printf("\n----------------------------------------\n");
		}
	}
}

void freememory(wordstat* stats)
{
	for (int i = 0; i < keyword_count; i++)
	{
		linenode* current = stats[i].line;
		while (current)
		{
			linenode* temp = current;
			current = current->next;
			free(temp);
		}
	}
	free(stats);
}

void buildnext(int* next, char* pattern, int len)
{
	next[0] = -1;
	int i = 0, j = -1;
	while (i < len - 1)
	{
		if (j == -1 || pattern[i] == pattern[j])
		{
			i++;
			j++;
			next[i] = (pattern[i] == pattern[j]) ? next[j] : j;
		}
		else
			j = next[j];
	}
}

int kmpmatch(const char* text, const char* pattern, int* next, int textlen, int patternlen)
{
	int i = 0, j = 0;
	while (i < textlen && j < patternlen)
	{
		if (j == -1 || text[i] == pattern[j])
		{
			i++;
			j++;
		}
		else
			j = next[j];
	}
	return (j == patternlen) ? 1 : 0;
}

int iswordboundary(const char* text, int pos, int textlen)
{
	if (pos == 0)
		return 1;
	if (pos > 0 && !isalpha((unsigned char)text[pos - 1]))
		return 1;
	return 0;
}

int iswordrightboundary(const char* text, int pos, int patternlen, int textlen) 
{
	if (pos + patternlen >= textlen || !isalpha((unsigned char)text[pos + patternlen]))
		return 1;
	return 0;
}

void processlinekmp(wordstat* stats, char* line, int linenum)
{
	int linelen = strlen(line);
	char* lower_line = (char*)malloc(linelen + 1);
	for (int k = 0; k < linelen; k++)
	{
		lower_line[k] = tolower((unsigned char)line[k]);
	}
	lower_line[linelen] = '\0';
	for (int i = 0; i < keyword_count; i++)
	{
		const char* keyword = stats[i].word;
		int patternlen = strlen(keyword);
		if (patternlen == 0)continue;
		int* next = (int*)malloc(sizeof(int) * patternlen);
		buildnext(next, keyword, patternlen);
		int pos = 0;
		while (pos <= linelen - patternlen)
		{
			if (iswordboundary(line, pos, linelen) && iswordrightboundary(line, pos, patternlen, linelen))
			{
				if (kmpmatch(lower_line + pos, keyword, next, linelen - pos, patternlen))
				{
					stats[i].count++;
					addline(&stats[i].line, linenum);
					pos += patternlen;
					continue;
				}
			}
			pos++;
		}
		free(next);
	}
	free(lower_line);
}

int main()
{
	wordstat* stats;
	FILE* file;
	char filename[100];
	char Line[1024];
	int line = 0;
	stats = (wordstat*)malloc(sizeof(wordstat) * keyword_count);
	if (!stats)
	{
		printf("内存分配失败\n");
		return 1;
	}

	initwordstats(stats);
	printf("请输入要统计的C语言源程序文件名: ");
	scanf("%s", filename);
	file = fopen(filename, "r");
	if (!file) {
		perror("无法打开文件");
		free(stats); // 出错时释放内存
		return 1;
	}
	while (fgets(Line, sizeof(Line), file))
	{
		line++;
		processlinekmp(stats, Line, line);
	}
	fclose(file);
	print(stats);
	freememory(stats);
	return 0;
}