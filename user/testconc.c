
#include "kernel/types.h"
#include "user/user.h"

#define N 6
#define DURACAO 200

int
main(void)
{
  int prioridades[N] = {-20, -10, 0, 5, 10, 19};
  int criados = 0;
  int falhas = 0;

  for (int i = 0; i < N; i++) {
    int pid = fork();

    if (pid < 0) {
      printf("Erro ao criar filho %d\n", i);
      falhas++;
      break;
    }

    if (pid == 0) {
      int valor = prioridades[i];

      if (setnice(valor) < 0) {
        printf("Erro ao definir nice %d\n", valor);
        exit(1);
      }

      volatile unsigned long contador = 0;
      int inicio = uptime();

      while (uptime() - inicio < DURACAO) {
        contador++;
      }

      printf("Filho %d (nice %d): %lu operacoes\n",
             i, valor, contador);

      exit(0);
    }

    criados++;
  }

  for (int i = 0; i < criados; i++) {
    int status;
    if (wait(&status) < 0 || status != 0)
      falhas++;
  }

  if (falhas == 0)
    printf("TESTE DE CONCORRENCIA PASSOU\n");
  else
    printf("TESTE DE CONCORRENCIA FALHOU\n");

  exit(falhas ? 1 : 0);
}
