#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

#define NPAGES 16
#define PAGE_SIZE 4096

int
main(void)
{
    struct meminfo antes, durante, depois;
    char *p;

    if (meminfo(&antes) < 0) {
        printf("Erro na consulta inicial\n");
        exit(1);
    }

    p = sbrk(NPAGES * PAGE_SIZE);

    if (p == (char *)-1) {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }

    for (int i = 0; i < NPAGES; i++) {
        p[i * PAGE_SIZE] = 1;
    }

    if (meminfo(&durante) < 0) {
        printf("Erro na segunda consulta\n");
        exit(1);
    }

    if (sbrk(-(NPAGES * PAGE_SIZE)) == (char *)-1) {
        printf("Erro ao liberar memoria\n");
        exit(1);
    }

    if (meminfo(&depois) < 0) {
        printf("Erro na consulta final\n");
        exit(1);
    }

    printf("Livre antes: %d KiB\n",
           (int)(antes.free_bytes / 1024));

    printf("Livre durante: %d KiB\n",
           (int)(durante.free_bytes / 1024));

    printf("Livre depois: %d KiB\n",
           (int)(depois.free_bytes / 1024));

    if (meminfo((struct meminfo *)0) == -1) {
        printf("Ponteiro nulo: erro tratado corretamente\n");
    }
    else {
        printf("Ponteiro nulo: FALHA no teste\n");
    }

    exit(0);
}
