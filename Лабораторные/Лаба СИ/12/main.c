#include <stdio.h>
#include <limits.h>

int main() {
    while (1) {
        printf("Ввод: ");
        
        int num;
        int result = scanf("%d", &num);
        
        if (result != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Цифры!\n\n");
            continue;
        }
        
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        
        if (num == 0) {
            printf("'0'\n\n");
            continue;
        }
        
        int temp = num;
        int digit_count = 0;
        
        while (temp != 0) {
            digit_count++;
            temp /= 10;
        }
        
        int zeros_to_add = 10 - digit_count;
        
        if (zeros_to_add <= 0) {
            printf("'%d'\n\n", num);
            continue;
        }
        
        long long result_num = num;
        for (int i = 0; i < zeros_to_add; i++) {
            result_num *= 10;
        }
        
        if (result_num > INT_MAX) {
            printf("'%lld'\n\n", result_num);
        } else {
            printf("'%d'\n\n", (int)result_num);
        }
    }
    
    return 0;
}