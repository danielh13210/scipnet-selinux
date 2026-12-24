#include "copyfile.h"
#include<stdio.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>

int main(int argc, char** argv) {
  if(argc!=2){
    printf("Usage: %s file\n",argv[0]);
    return 1;
  }
  if(unlink(argv[1])==-1){
    printf("error: failed to delete file\n");
  }
}
