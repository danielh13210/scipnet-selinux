#include <libpq-fe.h>
#include <string.h>
#include <stdlib.h>

PGconn* raisa_lock_db_conn=NULL;

int init_raisa_lock_conn(){
  const char *conninfo = "postgresql://postgres@localhost:5432/postgres";
  raisa_lock_db_conn = PQconnectdb(conninfo);
  if (PQstatus(raisa_lock_db_conn) != CONNECTION_OK){
    PQfinish(raisa_lock_db_conn);
    raisa_lock_db_conn=NULL;
    return -1;
  }
  return 0;
}

int close_raisa_lock_conn() {
  PQfinish(raisa_lock_db_conn);
  raisa_lock_db_conn=NULL;
}

char** find_by_source(const char* username,const char* original_file){
  const char *paramValues[2]={
    username,
    original_file
  };
  PGresult* res=PQexecParams(
    raisa_lock_db_conn,
    "SELECT copy FROM copies WHERE original=$2 AND copy_owner=$1",
    2,
    NULL,
    paramValues,
    NULL,
    NULL,
    0
  );
  if (PQresultStatus(res) != PGRES_TUPLES_OK) {
    PQclear(res);
    return NULL;
  }
  int num_results=PQntuples(res);
  char** results=malloc((1+num_results)*sizeof(char*));
  for(int i=0;i<num_results;i++){
    results[i]=strdup(PQgetvalue(res, i, 0));
    if(results[i]==NULL){
      PQclear(res);
      for(int j=0;j<i;j++){
        free(results[j]);
      }
      free(results);
    }
  }
  results[num_results]=NULL;
  PQclear(res);
  return results;
}


