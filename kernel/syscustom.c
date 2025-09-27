#include "include/types.h"
#include "include/riscv.h"
#include "include/param.h"
#include "include/stat.h"
#include "include/spinlock.h"
#include "include/proc.h"
#include "include/sleeplock.h"
#include "include/file.h"
#include "include/pipe.h"
#include "include/fcntl.h"
#include "include/fat32.h"
#include "include/syscall.h"
#include "include/string.h"
#include "include/printf.h"
#include "include/vm.h"
#include "include/kalloc.h"
#include "include/syscustom.h"

// xv6-k210 uses the template
// uint64 sys_call(void)
// parameters should be retrieved by argaddr

// getcwd(buf, size) -> addr
uint64
sys_cus_getcwd(void)
{
  uint64 addr;
  int size = 0;
  if (argaddr(1, (uint64 *)&size) < 0)
    return NULL;

  if (argaddr(0, &addr) < 0)
    return NULL;

  struct dirent *de = myproc()->cwd;
  char path[FAT32_MAX_PATH];
  char *s;
  int len;

  if (de->parent == NULL)
  {
    s = "/";
  }
  else
  {
    s = path + FAT32_MAX_PATH - 1;
    *s = '\0';
    while (de->parent)
    {
      len = strlen(de->filename);
      s -= len;
      if (s <= path) // can't reach root "/"
        return -1;
      strncpy(s, de->filename, len);
      *--s = '/';
      de = de->parent;
    }
  }

  // if (copyout(myproc()->pagetable, addr, s, strlen(s) + 1) < 0)
  if (copyout2(addr, s, strlen(s) + 1) < 0)
    return NULL;

  if (strlen(s) + 1 > FAT32_MAX_PATH || strlen(s) + 1 > size)
    return NULL;

  return addr;
}

// times depends on times, printf
// CAUTION: spinlock tickslock in proc.c
extern struct spinlock tickslock;
extern uint ticks;

uint64
sys_cus_times(void)
{
  uint64 taddr;
  // Extract the user-provided pointer argument
  if (argaddr(0, &taddr) < 0)
    return -1;

  uint xticks;
  // Safely read the ticks value
  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);

  // Copy the value to user space
  // Sense we don't trust user space, we use copyout
  //
  if (copyout2(taddr, (char *)&xticks, sizeof(xticks)) < 0)
    return -1;

  // Return the tick count
  return xticks;
}

uint64
sys_cus_uname(void)
{
  uint64 addr;
  if (argaddr(0, &addr) < 0)
  {
    return -1;
  }

  utsname name;
  strncpy(name.sysname, "xv6-k210", sizeof(name.sysname));
  strncpy(name.nodename, "k210-board", sizeof(name.nodename));
  strncpy(name.release, "0.1", sizeof(name.release));
  strncpy(name.version, "Unkown", sizeof(name.version));
  strncpy(name.machine, "riscv64", sizeof(name.machine));
  strncpy(name.domainname, "localdomain", sizeof(name.domainname));

  if (copyout2(addr, (char *)&name, sizeof(name)) < 0)
  {
    return -1;
  }

  return 0;
}

uint64
sys_cus_brk(void)
{
  uint64 end_addr;
  uint64 cur_addr = myproc()->sz;
  int delta;

  if(argaddr(0, &end_addr) < 0)
    return -1;

  if(end_addr == 0)
    return cur_addr;

  /* sanity checks:
     - end_addr must not be below current data/heap start (if you have one),
     - end_addr must be <= MAX_USER_ADDR (e.g., TRAMPOLINE or PHYSTOP),
     - compute signed delta carefully.
  */
  if(end_addr < cur_addr){
    /* shrinking: compute negative delta as signed int */
    delta = (int)(end_addr - cur_addr); /* careful: ensure no truncation */
  } else {
    uint64 udelta = end_addr - cur_addr;
    if(udelta > CUS_INT_MAX) /* or other reasonable guard */
      return -1;
    delta = (int)udelta;
  }

  if(growproc(delta) < 0)
    return -1;

  return 0;
}

/*
* TODO:
* 1. implement sys_cus_mmap in include/sysfile.c
*/
