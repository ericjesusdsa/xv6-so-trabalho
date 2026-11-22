#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int pid;
  int inicio;
  volatile unsigned long contador;

  pid = fork();

  if (pid < 0) {
    printf("Erro ao criar processo\n");
    exit(1);
  }

  if (pid == 0) {
    // Processo filho: prioridade menor
    setnice(10);

    contador = 0;
    inicio = uptime();

    while (uptime() - inicio < 300) {
      contador++;
    }

    printf("Filho (nice 10): %lu operacoes\n", contador);
    exit(0);
  }

  // Processo pai: prioridade padrao
  setnice(0);

  contador = 0;
  inicio = uptime();

  while (uptime() - inicio < 300) {
    contador++;
  }

  printf("Pai (nice 0): %lu operacoes\n", contador);

  wait(0);
  exit(0);
}
