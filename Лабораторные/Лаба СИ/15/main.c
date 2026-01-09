#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
int main() {
    int mat[MAX][MAX], strok = 0, stolb = 0;
    char line[1000];
    
    while (fgets(line, sizeof(line), stdin) && strok < MAX) {
        stolb = 0;
        char *token = strtok(line, " \t\n");
        while (token) {
            mat[strok][stolb++] = atoi(token);
            token = strtok(NULL, " \t\n");
        }
        strok++;
    }
    
    if (strok == 1 && stolb > 1) {
        for (int i = 1; i < stolb; i++) {
            mat[i][0] = mat[0][i];
        }
        strok = stolb;
        stolb = 1;
    } else if (stolb == 1 && strok > 1) {
        for (int j = 1; j < strok; j++) {
            mat[0][j] = mat[j][0];
        }
        stolb = strok;
        strok = 1;
    }
    
    if (strok == 1 || stolb == 1) {
        for (int i = 0; i < strok; i++) {
            for (int j = 0; j < stolb; j++) {
                printf("%d ", mat[i][j]);
            }
            printf("\n");
        }
        return 0;
    }
    
    int n = 2;
    
    int layers = (strok < stolb ? strok : stolb) / 2;
    
    for (int layer = 0; layer < layers; layer++) {
        int top = layer, bottom = strok - 1 - layer;
        int left = layer, right = stolb - 1 - layer;
        
        int count = 2*(bottom-top+1) + 2*(right-left+1) - 4;
        int *arr = malloc(count * sizeof(int));
        int idx = 0;
        
        for (int i = top; i <= bottom; i++) arr[idx++] = mat[i][left];
        for (int j = left+1; j <= right; j++) arr[idx++] = mat[bottom][j];
        for (int i = bottom-1; i >= top; i--) arr[idx++] = mat[i][right];
        for (int j = right-1; j > left; j--) arr[idx++] = mat[top][j];
        
        int shift = n % count;
        for (int s = 0; s < shift; s++) {
            int last = arr[count-1];
            for (int i = count-1; i > 0; i--) arr[i] = arr[i-1];
            arr[0] = last;
        }
        
        idx = 0;
        for (int i = top; i <= bottom; i++) mat[i][left] = arr[idx++];
        for (int j = left+1; j <= right; j++) mat[bottom][j] = arr[idx++];
        for (int i = bottom-1; i >= top; i--) mat[i][right] = arr[idx++];
        for (int j = right-1; j > left; j--) mat[top][j] = arr[idx++];
        
        free(arr);
    }
    
    for (int i = 0; i < strok; i++) {
        for (int j = 0; j < stolb; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}