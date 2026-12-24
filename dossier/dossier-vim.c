#include<sys/stat.h>
#include<sys/sendfile.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<errno.h>
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<selinux/selinux.h>
#include<string.h>
#include "copyfile.h"

int main(int argc, char** argv) {
  if(argc!=2){
    printf("Usage: %s <filename>\n",argv[0]);
    return 1;
  }
  umask(0077);
  struct stat st;
  char* tmp_file_name;
  if(stat(argv[1],&st)==-1){
    printf("error: failed to open file\n");
    return 1;
  } else if (!S_ISREG(st.st_mode)){
    printf("error: not a file");
    return 1;
  } else {
    tmp_file_name=malloc(strlen(argv[1])+4+1);
    strcpy(tmp_file_name,argv[1]);
    strcat(tmp_file_name,".tmp");
    int error=copy_file_sendfile(argv[1],tmp_file_name);
    if(error==-1){
      printf("error: failed to create backup\n");
      return 1;
    }
  }
  int pid=fork();
  if(pid==0){
    char* dvim_argv[]={"vim","-n","-c","set nobackup nowritebackup",tmp_file_name,NULL};
    execv("/bin/dvim",dvim_argv);
    printf("error: editor failed to launch\n");
    return 1;
  } else if(pid>0){
    int status=0;
    wait(&status);
    rename(tmp_file_name,argv[1]);
    free(tmp_file_name);
  } else {
    free(tmp_file_name);
    printf("error: editor failed to launch\n");
  }
}
