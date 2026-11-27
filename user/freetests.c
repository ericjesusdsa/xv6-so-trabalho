
#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

#define FILHOS    4
#define ITERACOES 200
#define PAGINA    4096

int
main(void)
{
  struct meminfo info;
  int fd[2];
  char sinal = 'x';

  // TESTE 06: endereco invalido nao nulo

  if (meminfo(&info) != 0) {
    printf("ERRO: consulta inicial falhou\n");
    exit(1);
  }

  if (meminfo((struct meminfo *)0xffffffffffffffffULL) != -1) {
    printf("ERRO: endereco invalido foi aceito\n");
    exit(1);
  }

  if (meminfo(&info) != 0) {
    printf("ERRO: consulta apos endereco invalido\n");
    exit(1);
  }

  printf("T-FREE-06: endereco invalido rejeitado OK\n");

  // TESTE 07: consultas concorrentes com alocacao

  if (pipe(fd) < 0) {
    printf("ERRO: criacao do pipe\n");
    exit(1);
  }

  for (int i = 0; i < FILHOS; i++) {
    int pid = fork();

    if (pid < 0) {
      printf("ERRO: fork falhou\n");
      exit(1);
    }

    if (pid == 0) {
      close(fd[1]);

      if (read(fd[0], &sinal, 1) != 1)
        exit(1);

      close(fd[0]);

      for (int j = 0; j < ITERACOES; j++) {
        char *p = sbrk(PAGINA);

        if (p == (char *)-1)
          exit(1);

        p[0] = 1;

        if (meminfo(&info) != 0)
          exit(1);

        if (info.total_bytes == 0 || info.free_bytes > info.total_bytes ||
            info.free_bytes % PAGINA != 0)
          exit(1);

        if (sbrk(-PAGINA) == (char *)-1)
          exit(1);

        if (meminfo(&info) != 0)
          exit(1);

        if (info.total_bytes == 0 || info.free_bytes > info.total_bytes ||
            info.free_bytes % PAGINA != 0)
          exit(1);
      }

      exit(0);
    }
  }

  close(fd[0]);

  for (int i = 0; i < FILHOS; i++) {
    if (write(fd[1], &sinal, 1) != 1) {
      printf("ERRO: sincronizacao dos processos\n");
      exit(1);
    }
  }

  close(fd[1]);

  for (int i = 0; i < FILHOS; i++) {
    int status;

    if (wait(&status) < 0 || status != 0) {
      printf("ERRO: teste de concorrencia falhou\n");
      exit(1);
    }
  }

  printf("T-FREE-07: concorrencia OK\n");
  printf("4 processos, 200 iteracoes por processo\n");
  printf("Todos os testes adicionais passaram\n");

  exit(0);
}
