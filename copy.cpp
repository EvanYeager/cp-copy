#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

const int MEMSIZE = 64;

int main(int argc, char* argv[]) {
  const int argNum = argc - 1;

  if (argNum == 0) {
    std::cout << argv[0] << ": missing file operand\n";
    return EINVAL;
  }
  if (argNum == 1) {
    std::cout << argv[0] << ": missing destination file operand after " << argv[1] << "\n";
    return EINVAL;
  }

  char* buffer[MEMSIZE];
  struct stat fileStats;

  if (argNum == 2) { // one source file being copied
    stat(argv[1], &fileStats);
    int sourcefd = open(argv[1], O_RDONLY);

    int targetfd = creat(argv[2], fileStats.st_mode);
    int bytesRead;
    while ((bytesRead = read(sourcefd, buffer, MEMSIZE))) {
      write(targetfd, buffer, bytesRead);
    }
  }

  else { // a group of files being copied to a directory
    int dirfd = open(argv[argc - 1], O_RDONLY); // open target directory
    for (int i = 1; i < argNum; i++) {
      stat(argv[i], &fileStats);
      int sourcefd = open(argv[i], O_RDONLY);

      int targetfd = openat(dirfd, argv[i], O_CREAT|O_WRONLY|O_TRUNC, fileStats.st_mode);
      // int targetfd = creat(argv[2], fileStats.st_mode);
      int bytesRead;
      while ((bytesRead = read(sourcefd, buffer, MEMSIZE))) {
        write(targetfd, buffer, bytesRead);
      }
      
    }
  }

  
  return 0;
}
