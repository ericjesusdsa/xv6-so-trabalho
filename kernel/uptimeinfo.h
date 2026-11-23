#ifndef UPTIMEINFO_H
#define UPTIMEINFO_H

#include "types.h"

struct uptimeinfo {
  uint64 ticks;
  int used;
  int sleeping;
  int runnable;
  int running;
  int zombie;
};

#endif
