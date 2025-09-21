#ifndef SYSCUSTOM_H
#define SYSCUSTOM_H

#include "types.h"

typedef struct {
	char sysname[65];
	char nodename[65];
	char release[65];
	char version[65];
	char machine[65];
	char domainname[65];
} utsname ;

uint64 sys_cus_getcwd(void);
uint64 sys_cus_times(void);
uint64 sys_cus_uname(void);


#endif