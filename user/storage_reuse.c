#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"

int
main()
{
  char buf[BSIZE];
  int fd, i;

  memset(buf, 0, sizeof(buf));

  // First allocation
  fd = open("reuse1", O_CREATE | O_WRONLY);
  if(fd < 0){
    printf("storage_reuse: cannot create first file\n");
    exit(-1);
  }

  for(i = 0; i < 65803; i++){
    if(write(fd, buf, BSIZE) != BSIZE){
      printf("storage_reuse: first write failed at block %d\n", i);
      exit(-1);
    }
  }

  close(fd);

  // Delete first file
  if(unlink("reuse1") < 0){
    printf("storage_reuse: cannot delete first file\n");
    exit(-1);
  }

  // Allocate blocks again
  fd = open("reuse2", O_CREATE | O_WRONLY);
  if(fd < 0){
    printf("storage_reuse: cannot create second file\n");
    exit(-1);
  }

  for(i = 0; i < 65803; i++){
    if(write(fd, buf, BSIZE) != BSIZE){
      printf("storage_reuse: second write failed at block %d\n", i);
      exit(-1);
    }
  }

  close(fd);
  unlink("reuse2");

  printf("storage_reuse: passed!\n");
  exit(0);
}

