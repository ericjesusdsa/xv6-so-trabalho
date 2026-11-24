#include "kernel/types.h"
#include "kernel/uptimeinfo.h"
#include "user/user.h"

int
main(void)
{
  struct uptimeinfo antes, depois;
  int total;

  if (uptimeinfo(&antes) < 0) {
    printf("ERRO: consulta inicial falhou\n");
    exit(1);
  }

  printf("Teste 1: consulta inicial OK\n");

  total =
    antes.used + antes.sleeping + antes.runnable + antes.running + antes.zombie;

  if (total < 1) {
    printf("ERRO: contagem invalida de processos\n");
    exit(1);
  }

  printf("Teste 2: contagem de processos OK\n");

  if (uptimeinfo((struct uptimeinfo *)0) != -1) {
    printf("ERRO: ponteiro nulo foi aceito\n");
    exit(1);
  }

  printf("Teste 3: ponteiro nulo rejeitado\n");

  if (uptimeinfo((struct uptimeinfo *)0xffffffffffffffffULL) != -1) {
    printf("ERRO: endereco invalido foi aceito\n");
    exit(1);
  }

  printf("Teste 4: endereco invalido rejeitado\n");

  if (uptimeinfo(&depois) < 0) {
    printf("ERRO: segunda consulta falhou\n");
    exit(1);
  }

  if (depois.ticks < antes.ticks) {
    printf("ERRO: contador de ticks retrocedeu\n");
    exit(1);
  }

  printf("Teste 5: contador de ticks consistente\n");

  struct uptimeinfo inicio, durante, fim;
  int fd[2], pid, status;
  char sinal = 'x';

  if (uptimeinfo(&inicio) < 0 || pipe(fd) < 0) {
    printf("ERRO: preparacao do teste de processos\n");
    exit(1);
  }

  pid = fork();

  if (pid < 0) {
    printf("ERRO: fork falhou\n");
    exit(1);
  }

  if (pid == 0) {
    close(fd[1]);

    if (read(fd[0], &sinal, 1) != 1)
      exit(1);

    close(fd[0]);
    exit(0);
  }

  close(fd[0]);

  if (uptimeinfo(&durante) < 0) {
    printf("ERRO: consulta durante o fork\n");
    exit(1);
  }

  int total_inicio = inicio.used + inicio.sleeping + inicio.runnable +
                     inicio.running + inicio.zombie;

  int total_durante = durante.used + durante.sleeping + durante.runnable +
                      durante.running + durante.zombie;

  if (total_durante < total_inicio + 1) {
    printf("ERRO: processo filho nao contabilizado\n");
    exit(1);
  }

  if (write(fd[1], &sinal, 1) != 1) {
    printf("ERRO: liberacao do processo filho\n");
    exit(1);
  }

  close(fd[1]);

  if (wait(&status) != pid || status != 0) {
    printf("ERRO: encerramento do processo filho\n");
    exit(1);
  }

  if (uptimeinfo(&fim) < 0) {
    printf("ERRO: consulta apos wait\n");
    exit(1);
  }

  int total_fim =
    fim.used + fim.sleeping + fim.runnable + fim.running + fim.zombie;

  if (total_fim != total_inicio) {
    printf("ERRO: contagem nao retornou ao valor inicial\n");
    exit(1);
  }

  printf("Processos antes: %d\n", total_inicio);
  printf("Processos durante: %d\n", total_durante);
  printf("Processos depois: %d\n", total_fim);

  printf("Teste 6: criacao e encerramento de processo OK\n");

  int filhos = 4;

  for (int i = 0; i < filhos; i++) {
    int pid_filho = fork();

    if (pid_filho < 0) {
      printf("ERRO: fork no teste de concorrencia\n");
      exit(1);
    }

    if (pid_filho == 0) {
      struct uptimeinfo atual;
      uint64 ultimo_tick = 0;

      for (int j = 0; j < 200; j++) {
        if (uptimeinfo(&atual) < 0)
          exit(1);

        int ocupados = atual.used + atual.sleeping + atual.runnable +
                       atual.running + atual.zombie;

        if (ocupados < 1 || atual.ticks < ultimo_tick)
          exit(1);

        ultimo_tick = atual.ticks;
      }

      exit(0);
    }
  }

  for (int i = 0; i < filhos; i++) {
    int estado;

    if (wait(&estado) < 0 || estado != 0) {
      printf("ERRO: consulta concorrente falhou\n");
      exit(1);
    }
  }

  printf("Teste 7: consultas concorrentes OK\n");

  printf("Todos os testes basicos passaram\n");

  exit(0);
}
