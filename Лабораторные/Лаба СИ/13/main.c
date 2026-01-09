#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned int Set;

int isConsonant(char c) {
    c = tolower(c);
    static const unsigned int vowels = 
        (1u << ('a' - 'a')) |  
        (1u << ('e' - 'a')) |  
        (1u << ('i' - 'a')) |
        (1u << ('o' - 'a')) |  
        (1u << ('u' - 'a')) |  
        (1u << ('y' - 'a'));
    
    return c >= 'a' && c <= 'z' && !(vowels & (1u << (c - 'a')));
}

void addConsonant(Set *s, char c) {
    if (isConsonant(c)) *s |= 1u << (tolower(c) - 'a');
}

Set getSetFromSubstring(const char *str, int start, int end) {
    Set set = 0;
    for (int i = start; i < end; i++)
        addConsonant(&set, str[i]);
    return set;
}

char* readLine() {
    int cap = 256, len = 0;
    char *s = malloc(cap);
    if (!s) return NULL;
    
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        s[len++] = ch;
        if (len >= cap - 1) {
            cap *= 2;
            char *t = realloc(s, cap);
            if (!t) { free(s); return NULL; }
            s = t;
        }
    }
    s[len] = '\0';
    return (len || ch != EOF) ? s : (free(s), NULL);
}

int main() {
    printf("Введите строку: ");
    char *str = readLine();
    if (!str) return 1;
    
    Set common = 0;
    int first = 1;
    
    for (int i = 0; str[i]; i++) {
        while (str[i] && strchr(" ,.;!?:-\t", str[i])) i++;
        int start = i;
        
        while (str[i] && !strchr(" ,.;!?:-", str[i])) i++;
        int end = i;
        
        if (end > start) {
            Set wset = getSetFromSubstring(str, start, end);
            common = first ? wset : common & wset;
            first = 0;
        }
        
        if (!str[i]) break;
    }
    
    int found = 0;
    for (char c = 'a'; c <= 'z'; c++) {
        if (isConsonant(c) && (common & (1u << (c - 'a')))) {
            printf("Согласная '%c' есть во всех словах\n", c);
            found = 1;
        }
    }
    if (!found) printf("Нет согласной\n");
    
    free(str);
    return 0;
}