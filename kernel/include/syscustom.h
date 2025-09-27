#ifndef SYSCUSTOM_H
#define SYSCUSTOM_H

#include "types.h"
#include "stat.h"

typedef struct
{
	char sysname[65];
	char nodename[65];
	char release[65];
	char version[65];
	char machine[65];
	char domainname[65];
} utsname;


uint64 sys_cus_getcwd(void);
uint64 sys_cus_times(void);
uint64 sys_cus_uname(void);
uint64 sys_cus_brk(void);

#define CUS_INT_MAX ((1U << 31) - 1)


// sysfile.c
uint64 sys_cus_mmap(void);
uint64 sys_cus_munmap(void);
uint64 sys_cus_openat(void);

#endif