#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Circle {
  int rX, rY;
  int R;
};

struct Lunka {
  struct Circle odin, dva;
};


struct Point {
  int i, j;
};

bool isPointInCircle(const struct Point *p, const struct Circle * c) {
  int dx = p->j - c->rX;
  int dy = p->i - c->rY;
  return dx * dx + dy*dy <= c->R * c->R;
}

bool isPointInLunka(const struct Lunka *r, const struct Point *p) {
  return isPointInCircle(p, &r->odin) && isPointInCircle(p, &r->dva);
}

int mod(int a, int b) {
  return (a % b + b) % b;
}

int max(int a, int b) {
  return (a < b ? b : a);
}
int min(int a, int b) {
  return (a > b ? b : a);
}

int sign(int a) {
  return (a >= 0 ? 1 : -1);
}



int main() {
  struct Lunka r = {{-10, -10, 10}, {-20, -20, 10}};
  struct Point p = {-22, 29};
  int l = 4;

  int k = 0;
  while(k < 50 && !isPointInLunka(&r, &p)) {
    printf("k = %d, i = %d, j = %d\n", k, p.i, p.j);
    struct Point p0 = p;
    p.i = sign(min(p0.i, p0.j))*max(mod((p0.i+k), 20), mod((p0.j+l),20));
    p.j = abs(max(p0.i,p0.j)) - k*min(p0.j,l);
    l = (k-l)/(mod(((p0.i+p0.j+l)*(p0.i+p0.j+l)),5) + 1);

    k = k + 1;
  }
  
  if(isPointInLunka(&r, &p)) {
    printf("Точка в лунке: k = %d, i = %d, j = %d\n", k, p.i, p.j);
  } else {
    printf("Точка не попала в лунку: k = %d, i = %d, j = %d\n", k, p.i, p.j);
  }

    

  return 0;
}
