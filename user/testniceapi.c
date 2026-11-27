#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int valores[] = {-21, 20, -20, 19, 0, 10};
  int esperados[] = {-1, -1, 0, 0, 0, 0};
  int falhas = 0;

  printf("=== TESTES DA SYSCALL SETNICE ===\n");

  for (int i = 0; i < 6; i++) {
    int retorno = setnice(valores[i]);

    if (retorno == esperados[i]) {
      printf("PASSOU: setnice(%d) retornou %d\n",
             valores[i], retorno);
    } else {
      printf("FALHOU: setnice(%d) retornou %d, esperado %d\n",
             valores[i], retorno, esperados[i]);
      falhas++;
    }
  }

  // Teste de chamadas consecutivas
  for (int i = 0; i < 100; i++) {
    int valor = (i % 40) - 20;

    if (setnice(valor) != 0) {
      falhas++;
      break;
    }
  }

  // Restaurar prioridade padrao
  if (setnice(0) != 0)
    falhas++;

  if (falhas == 0) {
    printf("PASSOU: 100 chamadas consecutivas\n");
    printf("TODOS OS TESTES PASSARAM\n");
    exit(0);
  }

  printf("TOTAL DE FALHAS: %d\n", falhas);
  exit(1);
}
