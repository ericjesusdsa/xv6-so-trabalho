#include "kernel/types.h"
#include "kernel/uptimeinfo.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct uptimeinfo info;

  if (argc != 1) {
    printf("Uso: uptime\n");
    exit(1);
  }

  if (uptimeinfo(&info) < 0) {
    printf("uptime: erro ao consultar estatisticas\n");
    exit(1);
  }

  int total =
    info.used + info.sleeping + info.runnable + info.running + info.zombie;

  printf("Tempo de atividade: %d ticks\n", (int)info.ticks);
  printf("Entradas de processos ocupadas: %d\n", total);
  printf("Processos em criacao: %d\n", info.used);
  printf("Processos dormindo: %d\n", info.sleeping);
  printf("Processos prontos: %d\n", info.runnable);
  printf("Processos executando: %d\n", info.running);
  printf("Processos zumbis: %d\n", info.zombie);

  exit(0);
}
