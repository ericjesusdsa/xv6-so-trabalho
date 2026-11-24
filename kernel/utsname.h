#ifndef _UTSNAME_H_
#define _UTSNAME_H_

struct utsname {
  char sysname[32];
  char release[32];
  char machine[32];
};

#endif
