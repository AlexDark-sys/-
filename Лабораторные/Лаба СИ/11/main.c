#include <stdbool.h>
#include <stdio.h>
#include <string.h>

bool isNumber(char c) {
  return (c >= '0' && c <= '9');
}

bool isSpace(char c) {
  return (c == ' ' || c == '\n' || c == '\t');
}

int main(void) {
  int c;
  
  while((c = getchar()) != EOF) {
    if(isNumber(c)) {
      char number[100];
      int length = 0;
      
      number[length++] = (char)c;
      
      int nextChar;
      while((nextChar = getchar()) != EOF && !isSpace(nextChar) && isNumber(nextChar)) {
        if (length < 99) {
          number[length++] = (char)nextChar;
        }
      }
      
      number[length] = '\0';

      if (length < 10) {
        for (int i = 0; i < 10 - length; i++) {
          printf("0");
        }
      }
      
      printf("%s", number);
      
      if (nextChar != EOF) {
        printf("%c", (char)nextChar);
      }
    } else {
      printf("%c", (char)c);
    }
  }
  
  printf("\n");
  return 0;
}