#include <stddef.h>
#include <sys/syscall.h>
#include <errno.h>
#include <stdint.h>
// seccomp_data offsets on arm64: syscall 0, arch 4, args[4] 48.
struct rule {uint16_t code;uint8_t jt,jf;uint32_t k;};
struct program {unsigned short len; struct rule *filter;};
#define STOP_OUT {6,0,0,0x00050000u|EPERM}
#define NO_CALL(n) {0x15,0,1,SYS_##n},STOP_OUT
static int local_only(void){
 struct rule filter[]={
 {0x20,0,0,4},{0x15,1,0,0xc00000b7}, STOP_OUT,
 {0x20,0,0,0},NO_CALL(connect),NO_CALL(sendmsg),NO_CALL(sendmmsg),
 {0x15,0,6,SYS_sendto},
 {0x20,0,0,48},{0x15,1,0,0},STOP_OUT,
 {0x20,0,0,52},{0x15,1,0,0},STOP_OUT,
 {6,0,0,0x7fff0000}
 };
 struct program prog={sizeof(filter)/sizeof(filter[0]),filter};
 if(prctl(PR_SET_NO_NEW_PRIVS,1L,0L,0L,0L))return -1;
 return prctl(PR_SET_SECCOMP,2L,&prog,0L,0L);
}
