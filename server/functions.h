#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <netinet/in.h>
int tf_check_valid_input_address(char *str_address);
void *ft_animation(void *arg_animation);
int ft_send(int socket_fd,char *buf);
void *ft_connection(void *arg_connection);
struct ST_connection {
	int socket_fd ;
	struct sockaddr_in addr ;
};
#endif
