#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int valor = 0;
  int i = 0;
  int sinal = 1;

  // Verifica se foram informados o valor e o programa.
  if (argc < 3) {
    fprintf(2, "Uso: nice <valor> <programa> [argumentos]\n");
    exit(1);
  }

  // Verifica se o numero e negativo.
  if (argv[1][0] == '-') {
    sinal = -1;
    i = 1;
  }

  // Nao permite um sinal sem digitos.
  if (argv[1][i] == '\0') {
    fprintf(2, "nice: valor invalido\n");
    exit(1);
  }

  // Converte os digitos e rejeita caracteres invalidos.
  for (; argv[1][i] != '\0'; i++) {
    char c = argv[1][i];

    if (c < '0' || c > '9') {
      fprintf(2, "nice: valor invalido\n");
      exit(1);
    }

    valor = valor * 10 + (c - '0');

    // Impede valores excessivos e overflow.
    if (valor > 20) {
      fprintf(2, "nice: valor fora do intervalo\n");
      exit(1);
    }
  }

  valor *= sinal;

  // Intervalo permitido: -20 ate 19.
  if (valor < -20 || valor > 19) {
    fprintf(2, "nice: valor fora do intervalo\n");
    exit(1);
  }

  // Altera a prioridade do processo.
  if (setnice(valor) < 0) {
    fprintf(2, "nice: erro ao alterar prioridade\n");
    exit(1);
  }

  // Executa o programa solicitado.
  exec(argv[2], &argv[2]);

  fprintf(2, "nice: nao foi possivel executar %s\n", argv[2]);
  exit(1);
}
