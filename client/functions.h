#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <sys/socket.h>
#include <netinet/in.h>
void *ft_listen(void* arg);
void *ft_animation(void *arg);
int ft_send_all(int socket_fd, const char *buf);
struct ST_listen{
	int socket_fd;
	struct sockaddr_in addr;
};
#endif
