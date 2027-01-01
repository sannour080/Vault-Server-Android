#define _GNU_SOURCE
#include <sys/prctl.h>
#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "local.h"
int main(int argc,char **argv){
 if(argc==2 && !strcmp(argv[1],"--version")){puts("Vault engine guard 1");return 0;}
 if(argc<4)return 64;
 char *end=NULL;long parent=strtol(argv[1],&end,10);
 if(!end||*end||parent<=1||parent!=getppid())return 65;
 if(prctl(PR_SET_PDEATHSIG,SIGTERM,0,0,0)<0||parent!=getppid())return 65;
 int fd=open(argv[2],O_RDWR|O_CREAT|O_NOFOLLOW,0600);
 if(fd<0)return 66;
 struct flock lock={0};lock.l_type=F_WRLCK;lock.l_whence=SEEK_SET;
 if(fcntl(fd,F_SETLK,&lock)<0)return 67;
 if(parent!=getppid())return 65;
 /* Keep fd open across exec: the record lock belongs to this process. */
 const char *ip=getenv("ROCKET_ADDRESS"); if(!ip)return 69; if(!strcmp(ip,"127.0.0.1") && local_only()!=0){perror("Local isolation unavailable");return 70;}
 execv(argv[3],argv+3);
 return 68;
}
