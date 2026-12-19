#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include "functions.h"
int tf_check_valid_input_address(char *str_address)
{
	int digits = 0, dots = 0, index = 0, num = 0;
	while (str_address[index] != '\0')
	{
			if (str_address[index] >= '0' && str_address[index] <= '9')
			{
				num = num * 10 + (str_address[index] - '0');
				digits++;
				if (digits > 3 || num > 255)
					return -1;
			}
			else if (str_address[index] == '.'){
				if (digits == 0)
					return -1;
				dots++;
				if (dots == 0)
					return 0;
				digits = 0;
				num = 0;}
			else {
				return -1;
				}
			index++;

	}
	if (dots != 3)
		return -1 ;
	return 0;
}
void *ft_animation(void *arg_animation)
{
	(void)arg_animation;
	char NAME[] = "connecting";
	printf("%s",NAME);
	fflush(stdout);
	int j = 0 ;
	while(j < 3)
	{
		printf(".");
		fflush(stdout);
		sleep(1);
		j++;
	}
	return NULL ;
}
void *ft_connection(void *arg_connection)
{
	struct ST_connection *RIF = arg_connection;
	int connection_results = connect(RIF -> socket_fd,(struct sockaddr*)&RIF->addr, sizeof(RIF->addr));
	if (connection_results == -1)
	{
		perror("connect");
		return NULL ;
	}
	return NULL ;
}
int ft_send(int socket_fd, char *buf)
{
	int send_bytes ;
	int sizzeof = sizeof(buf);
	send_bytes = send(socket_fd, buf, sizzeof, 0);
	if (send_bytes == -1)
	{
		perror("send function");
		return -1 ;
	}
	return 1;
}
