#include "../raisa_locker.h"
#include<stdlib.h>
#include<stdio.h>

int main(){
  init_raisa_lock_conn();
  char** results=find_by_source("alice","/srv/scipnet/0XXX/SCP-001.scp");
  if(results==NULL){
    printf("Not configured\n");
    return 1;
  }
  for(int i=0;results[i]!=NULL;i++){
    char* ptr=results[i];
    printf("%d %s\n",i,ptr);
    free(ptr);
  }
  free(results);
  close_raisa_lock_conn();
  return 0;
}
