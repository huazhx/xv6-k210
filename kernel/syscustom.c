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

  if (de->parent == NULL) {
    s = "/";
  } else {
    s = path + FAT32_MAX_PATH - 1;
    *s = '\0';
    while (de->parent) {
      len = strlen(de->filename);
      s -= len;
      if (s <= path)          // can't reach root "/"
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