
#include "kernel/types.h"
#include "user/user.h"

#define DURACAO 300

void
trabalhar(char *nome)
{
  volatile unsigned long contador = 0;
  int inicio = uptime();

  while (uptime() - inicio < DURACAO) {
    contador++;
  }

  printf("%s: %lu operacoes\n", nome, contador);
}

int
main(void)
{
  int pid;

  // Define a prioridade antes de criar o filho.
  if (setnice(10) < 0) {
    printf("Erro ao definir nice do pai\n");
    exit(1);
  }

  pid = fork();

  if (pid < 0) {
    printf("Erro ao criar processo\n");
    exit(1);
  }

  if (pid == 0) {
    // O filho NAO chama setnice().
    // Deve herdar nice 10 do pai.
    trabalhar("Filho (nice 10 herdado)");
    exit(0);
  }

  // O pai muda sua prioridade depois do fork.
  // Isso nao deve alterar a prioridade do filho.
  if (setnice(0) < 0) {
    printf("Erro ao redefinir nice do pai\n");
    wait(0);
    exit(1);
  }

  trabalhar("Pai (nice 0)");

  wait(0);
  exit(0);
}
