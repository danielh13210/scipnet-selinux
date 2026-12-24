#include "copyfile.h"
#include<stdio.h>
#include<sys/stat.h>

int main(int argc, char** argv) {
  if(argc!=3){
    printf("Usage: %s source dest\n",argv[0]);
    return 1;
  }
  if(rename(argv[1],argv[2])==-1){
    printf("error: failed to rename\n");
    return 1;
  }
  return 0;
}
