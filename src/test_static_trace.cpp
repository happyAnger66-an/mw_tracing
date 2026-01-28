#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "mw_tracing/StaticTracepoint.h"

void func(int count) {
  MW_SDT(func, enter, count);
  printf("func enter\n");
  sleep(3);
}

int main(int argc, char* argv[]) {
  int total = atoi(argv[1]);
  for (int i = 0; i < total; i++) {
    func(i);
  }
  return 0;
}