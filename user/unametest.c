
#include "kernel/types.h"
#include "kernel/utsname.h"
#include "user/user.h"

#define PAGINA 4096
#define NUM_PROCESSOS 4
#define NUM_CONSULTAS 200

static int falhas = 0;

// Registra o resultado de cada teste.
static void
resultado(const char *nome, int passou)
{
  if (passou) {
    printf("PASSOU: %s\n", nome);
  } else {
    printf("FALHOU: %s\n", nome);
    falhas++;
  }
}

// Verifica os dados esperados do uname.
static int
dados_corretos(struct utsname *info)
{
  return strcmp(info->sysname, "xv6") == 0 &&
         strcmp(info->release, "xv6-riscv") == 0 &&
         strcmp(info->machine, "riscv64") == 0;
}

// Testa quatro processos consultando o kernel.
static int
teste_concorrencia(void)
{
  int criados = 0;
  int sucesso = 1;

  for (int i = 0; i < NUM_PROCESSOS; i++) {
    int pid = fork();

    if (pid < 0) {
      sucesso = 0;
      break;
    }

    if (pid == 0) {
      struct utsname info;

      for (int j = 0; j < NUM_CONSULTAS; j++) {
        if (uname(&info) != 0 || !dados_corretos(&info))
          exit(1);
      }

      exit(0);
    }

    criados++;
  }

  for (int i = 0; i < criados; i++) {
    int status = -1;

    if (wait(&status) < 0 || status != 0)
      sucesso = 0;
  }

  return sucesso;
}

int
main(void)
{
  struct utsname info;
  memset(&info, 0, sizeof(info));

  printf("\n=== TESTES DO UNAME ===\n");

  // Testes originais.
  int ret_valido = uname(&info);

  resultado("ponteiro valido", ret_valido == 0);

  int ret_nulo = uname((struct utsname *)0);
  resultado("ponteiro nulo rejeitado", ret_nulo == -1);

  int ret_invalido =
    uname((struct utsname *)0xFFFFFFFFFFFFFFFFULL);

  resultado("endereco invalido rejeitado",
            ret_invalido == -1);

  // Buffer que ultrapassa o limite do processo.
  uint64 limite = (uint64)sbrk(0);
  uint64 pagina = (limite + PAGINA - 1) &
                  ~((uint64)PAGINA - 1);

  int preparado = 1;
  int ret_limite = 0;

  if (pagina > limite) {
    if (sbrk((int)(pagina - limite)) == (char *)-1)
      preparado = 0;
  }

  if (preparado)
    ret_limite = uname((struct utsname *)(pagina - 1));

  resultado("buffer ultrapassando limite rejeitado",
            preparado && ret_limite == -1);

  // TESTE 1: Conteudo retornado.
  resultado("campos do sistema corretos",
            ret_valido == 0 && dados_corretos(&info));

  // TESTE 2: Codigos de retorno.
  resultado("codigos de retorno corretos",
            ret_valido == 0 &&
            ret_nulo == -1 &&
            ret_invalido == -1 &&
            preparado &&
            ret_limite == -1);

  // TESTE 3: Integridade da memoria.
  struct {
    char antes[16];
    struct utsname dados;
    char depois[16];
  } protegido;

  memset(&protegido, 0x5A, sizeof(protegido));

  int memoria_ok = uname(&protegido.dados) == 0;

  for (int i = 0; i < 16; i++) {
    if (protegido.antes[i] != 0x5A ||
        protegido.depois[i] != 0x5A)
      memoria_ok = 0;
  }

  resultado("integridade da memoria", memoria_ok);

  // TESTE 4: Limites de pagina.
  char *area = sbrk(3 * PAGINA);

  int fim_ok = 0;
  int cruzamento_ok = 0;

  if (area != (char *)-1) {
    uint64 inicio = ((uint64)area + PAGINA - 1) &
                    ~((uint64)PAGINA - 1);

    // Garante acesso as duas paginas, inclusive
    // em implementacoes com alocacao sob demanda.
    volatile char *p = (volatile char *)inicio;
    p[0] = 0;
    p[PAGINA] = 0;

    struct utsname *no_fim =
      (struct utsname *)(inicio + PAGINA -
                         sizeof(struct utsname));

    fim_ok = uname(no_fim) == 0 &&
             dados_corretos(no_fim);

    struct utsname *cruzando =
      (struct utsname *)(inicio + PAGINA -
                         sizeof(struct utsname) / 2);

    cruzamento_ok = uname(cruzando) == 0 &&
                    dados_corretos(cruzando);
  }

  resultado("estrutura no fim de pagina valida", fim_ok);
  resultado("estrutura cruzando paginas validas",
            cruzamento_ok);

  // TESTE 5: Chamadas consecutivas.
  int repeticoes_ok = 1;

  for (int i = 0; i < 100; i++) {
    struct utsname atual;

    if (uname(&atual) != 0 || !dados_corretos(&atual)) {
      repeticoes_ok = 0;
      break;
    }
  }

  resultado("100 chamadas consecutivas", repeticoes_ok);

  // TESTE 6: Concorrencia.
  resultado("4 processos com 800 consultas",
            teste_concorrencia());

  // Resultado final.
  printf("\n=== RESULTADO FINAL ===\n");

  if (falhas == 0) {
    printf("TODOS OS TESTES PASSARAM\n");
    exit(0);
  }

  printf("%d teste(s) falharam\n", falhas);
  exit(1);
}
