// init: The initial user-level program

#include "kernel/include/types.h"
#include "kernel/include/stat.h"
#include "kernel/include/file.h"
#include "kernel/include/fcntl.h"
#include "xv6-user/user.h"

char *argv[] = {0};
char *name[] = {"getpid", "getcwd", "write", "times", "uname", \
                "brk", "munmap", "mmap" \
               };

int main(void)
{
  int pid, status;

  dev(O_RDWR, CONSOLE, 0);
  dup(0); // stdout
  dup(0); // stderr

  int num = sizeof(name) / sizeof(name[0]);

  for (int i = 0; i < num; i++)
  {
    pid = fork();
 
    if (pid == 0)
    {
      exec(name[i], argv);
    }
    wait(&status);
  }

  shutdown();
  exit(0);
}
