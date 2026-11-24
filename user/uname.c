#include "kernel/types.h"
#include "kernel/utsname.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct utsname info;

  if (argc != 1) {
    fprintf(2, "Uso: uname\n");
    exit(1);
  }

  if (uname(&info) < 0) {
    fprintf(2, "uname: erro ao obter informacoes do sistema\n");
    exit(1);
  }

  printf("Sistema: %s\n", info.sysname);
  printf("Versao: %s\n", info.release);
  printf("Arquitetura: %s\n", info.machine);

  exit(0);
}
