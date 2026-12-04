/* Offline Darwin stream disconnect regression; LGPL-2.1-or-later. */
#include <stdio.h>
#if defined(__APPLE__)
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/uio.h>
#include <poll.h>
#include <unistd.h>
#include <errno.h>
#include <smb2/smb2.h>
#include <smb2/libsmb2.h>
static int accept_cb(int fd, void *data) { *(int *)data=fd; return 0; }
int main(void) {
 signal(SIGPIPE,SIG_DFL);
 int listener=-1, accepted=-1;
 if(smb2_bind_and_listen(0,2,&listener)) return 2;
 struct sockaddr_in a; socklen_t size=sizeof(a); getsockname(listener,(void *)&a,&size);
 a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
 int client=socket(AF_INET,SOCK_STREAM,0);
 if(connect(client,(void *)&a,sizeof(a))) return 3;
 if(smb2_accept_connection_async(listener,1000,accept_cb,&accepted) || accepted<0) return 4;
 int value=0;size=sizeof(value);getsockopt(accepted,SOL_SOCKET,SO_NOSIGPIPE,&value,&size);
 printf("accepted socket SO_NOSIGPIPE=%d\n",value);fflush(stdout);
 struct linger l={1,0};setsockopt(client,SOL_SOCKET,SO_LINGER,&l,sizeof(l));close(client);
 struct pollfd p={accepted,POLLIN,0};poll(&p,1,1000);
 char byte;recv(accepted,&byte,1,0);
 struct iovec v={(void *)"reply",5};
 for(int i=0;i<8;i++) { writev(accepted,&v,1);usleep(1000); }
 if(!value) { puts("FAIL socket remains unprotected"); return 1; }
 puts("PASS socket writes after peer close return errors without killing process");
 close(accepted);close(listener);return 0;
}

#else
int main(void) { puts("SKIP Darwin socket SIGPIPE regression"); return 0; }
#endif
