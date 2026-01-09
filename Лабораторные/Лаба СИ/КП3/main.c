#include <stdio.h>
#include <math.h>
#include <float.h>

double machine_epsilon() {
    double eps = 1.0;
    while (1.0 + eps / 2.0 > 1.0) {
        eps /= 2.0;
    }
    return eps;
}

double taylor_3_pow(double x, double eps, int *iterations) {
    double sum = 1.0;  
    double term = 1.0;        
    double ln3 = log(3.0);
    int n = 1;
    
    while (1) {
        term *= (x * ln3) / n; 
        double new_sum = sum + term;
        
        if (fabs(new_sum - sum) <= eps || n >= 100) {
            *iterations = n;
            return new_sum;
        }
        
        sum = new_sum;
        n++;
    }
}

int main() {
    int k;

    printf("Введите коэффициент k: ");
    if (scanf("%d", &k) != 1) {
        printf("Неправильный ввода! k=4\n");
        k = 4;
    }

    if (k <= 0) {
        printf("k >= 0. Используется k=4\n");
        k = 4;
    }
    
    double eps_machine = machine_epsilon();
    double eps = eps_machine * k;
    
    double a = 0.0; 
    double b = 1.0;
    int n = 20;      
    int points = n + 1; 
    
    printf("\nТаблица значений f(x) = 3^x\n");
    printf("x\t\tТейлор\t\t\tpow(3,x)\t\t\tИтерации\n");

    
    for (int i = 0; i < points; i++) {
        double x = a + i * (b - a) / n;
        
        int iterations = 0;
        double taylor_val = taylor_3_pow(x, eps, &iterations);
        double builtin_val = pow(3.0, x);

        printf("%.6f\t%.15f\t%.15f\t%d\n",
               x, taylor_val, builtin_val, iterations);
    }
    
    return 0;
}