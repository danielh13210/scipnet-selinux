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

int copy_file_sendfile(const char *src, const char *dst) {
    int in_fd = open(src, O_RDONLY);
    if (in_fd < 0) return -1;

    struct stat st;
    if (fstat(in_fd, &st) < 0) {
        int saved = errno;
        close(in_fd);
        errno = saved;
        return -1;
    }

    int out_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode & 07777);
    if (out_fd < 0) {
        int saved = errno;
        close(in_fd);
        errno = saved;
        return -1;
    }

    off_t offset = 0;
    for (;;) {
        ssize_t n = sendfile(out_fd, in_fd, &offset, 0x7ffff000);
        if (n == 0) break;
        if (n < 0) {
            if (errno == EINTR) continue;
            int saved = errno;
            close(in_fd);
            close(out_fd);
            errno = saved;
            return -1;
        }
    }

    if (close(in_fd) < 0) {
        close(out_fd);
        return -1;
    }
    if (close(out_fd) < 0) return -1;
    return 0;
}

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
