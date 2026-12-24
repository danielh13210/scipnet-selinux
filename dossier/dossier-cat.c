#include "copyfile.h"
#include<stdio.h>
#include<sys/stat.h>

int main(int argc, char** argv) {
  if(argc!=2){
    printf("Usage: %s file\n",argv[0]);
    return 1;
  }
  umask(0077);
  if(output_file(argv[1],1)==-1) {
    printf("error: failed to output file\n");
    return 1;
  }
}
