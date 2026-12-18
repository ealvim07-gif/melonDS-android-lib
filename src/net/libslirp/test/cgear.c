#include "slirp.h"
#include <assert.h>
#include <stdio.h>
struct in_addr loopback_addr;
int get_dns_addr(struct in_addr *ip){return -1;}
int get_dns6_addr(struct in6_addr *ip, uint32_t *id){return -1;}
int main(void){
 Slirp s={0}; struct socket so={0}; so.slirp=&s;
 loopback_addr.s_addr=htonl(INADDR_LOOPBACK);
 s.vhost_addr.s_addr=htonl(0x0a400001);
 s.vnetwork_addr.s_addr=htonl(0x0a400000);
 s.vnetwork_mask.s_addr=htonl(0xffffff00);
 so.so_faddr=s.vhost_addr;so.fhost.sin.sin_family=AF_INET;
 int pairs[][3]={{17,53,15353},{6,80,18080},{6,443,18443},{6,29900,29900},{17,80,80},{6,53,53}};
 for(int i=0;i<6;i++){
  so.so_type=pairs[i][0];so.so_fport=htons(pairs[i][1]);
  struct sockaddr_storage a=so.fhost.ss;
  assert(!sotranslate_out(&so,&a));
  struct sockaddr_in *addr=(void*)&a;
  assert(addr->sin_addr.s_addr==loopback_addr.s_addr && addr->sin_port==htons(pairs[i][2]));
  if(i==0){sotranslate_in(&so,&a);assert(addr->sin_addr.s_addr==s.vhost_addr.s_addr && addr->sin_port==htons(53));}
 }
 so.so_type=6;so.so_fport=htons(443);
 s.disable_host_loopback=true;
 struct sockaddr_storage a=so.fhost.ss;assert(sotranslate_out(&so,&a)<0);
 s.disable_host_loopback=false;so.so_faddr.s_addr=htonl(0xc0000201);
 a=so.fhost.ss;assert(!sotranslate_out(&so,&a));assert(!memcmp(&a,&so.fhost.ss,sizeof a));
 puts("Local port mapping OK");
}
