#include "kernel/types.h"
#include "kernel/meminfo.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    struct meminfo info;

    if (argc != 1) {
        printf("Uso: free\n");
        exit(1);
    }

    if (meminfo(&info) < 0) {
        printf("free: erro ao consultar memoria\n");
        exit(1);
    }

    uint64 used_bytes = info.total_bytes - info.free_bytes;

    printf("Memoria (KiB):\n");
    printf("Total: %d\n", (int)(info.total_bytes / 1024));
    printf("Usada: %d\n", (int)(used_bytes / 1024));
    printf("Livre: %d\n", (int)(info.free_bytes / 1024));

    exit(0);
}
