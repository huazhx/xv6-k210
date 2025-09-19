#include "kernel/include/fcntl.h"
#include "kernel/include/types.h"
#include "kernel/include/syscall.h"
#include "xv6-user/user.h"

int main() {
  stat_syscall();
  printf("\n");
  stat_syscall();
  printf("\n");
  stat_syscall();
  printf("\n");
  shutdown();
  return 0;
}