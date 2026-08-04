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
  int bytesRead;
  struct stat fileStats;
  stat(argv[1], &fileStats);
  int sourcefd = open(argv[1], O_RDONLY);
  bytesRead = read(sourcefd, buffer, MEMSIZE);

  int targetfd = creat(argv[2], fileStats.st_mode);
  write(targetfd, buffer, bytesRead);
  
  return 0;
}
