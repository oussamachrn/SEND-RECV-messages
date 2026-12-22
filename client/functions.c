#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include "functions.h"
void *ft_listen(void *arg)
{
	struct ST_listen *conn = arg ;
	conn->addr.sin_family = AF_INET ;
	conn->addr.sin_port = htons(8080);
	conn->addr.sin_addr.s_addr = INADDR_ANY;
	int result ;
	int *ptr = &conn->socket_fd;
	*ptr = socket(AF_INET, SOCK_STREAM, 0);
	if (*ptr == -1)
	{
		perror("socket");
		return NULL ;
	}
	result = bind(*ptr, (struct sockaddr*)&conn->addr, sizeof(conn->addr));
	if (result == -1)
	{
		perror("bind");
		close(*ptr);
		return NULL ;
	}
	result = listen (*ptr, 1);
	if (result == -1) 
	{
		perror("listen");
		close (*ptr);
		return 	NULL ;
	}
	result = accept(*ptr, NULL, NULL);
	if(result == -1)
	{
		perror("accept");
		close (*ptr);
		return NULL ;
	}
	return NULL ;
}
void *ft_animation(void *arg)
{
	(void)arg ;
	int i = 0 ;
	char NAME[] = "connecting";
	printf("%s", NAME);
	fflush(stdout);
	for(i = 0;i < 3;i++)
	{
		printf(".");
		fflush(stdout);
		sleep(1);
	}
	return NULL ;
}
int ft_send_all(int socket_fd,char const *buf)
{
	int send_return ;
	send_return = send(socket_fd, buf, strlen(buf), 0);
	if (send_return == -1)
	{
		perror("send");
		return -1 ;
	}
	send_return = send (socket_fd," ", 1,0);
	if(send_return == -1)
	{
		perror("send");
		return -1;
	}
	return 0 ;
}
