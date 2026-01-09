#include <stdio.h>

#define MAX_SIZE 100

int main() {
    int matrix[MAX_SIZE][MAX_SIZE];
    int strok, stolb;
    
    printf("Это ввод количества строк и столбцов: ");
    if (scanf("%d %d", &strok, &stolb) != 2) {
        printf("Ошибка ввода размеров\n");
        return 1;
    }
    
    printf("Тут вводим матрицу, по заданым параметрам %dx%d:\n", strok, stolb);
    for (int i = 0; i < strok; i++) {
        for (int j = 0; j < stolb; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
    for (int d = 0; d < strok + stolb - 1; d++) {
        if (d % 2 == 0) {
            int start_i = (d < stolb) ? 0 : d - stolb + 1;
            int end_i = (d < strok) ? d : strok - 1;
            
            for (int i = end_i; i >= start_i; i--) {
                int j = d - i;
                printf("%d ", matrix[i][j]);
            }
        } else {
            int start_i = (d < stolb) ? 0 : d - stolb + 1;
            int end_i = (d < strok) ? d : strok - 1;
            
            for (int i = start_i; i <= end_i; i++) {
                int j = d - i;
                printf("%d ", matrix[i][j]);
            }
        }
    }
    
    printf("\n");
    return 0;
}