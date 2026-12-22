#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "functions.h"
int main(int argc, char **argv)
{
	int results;
	if (argc == 1)
	{
		printf("less arguements\n") ;
		return 1;
	}
	struct ST_listen conn;
	pthread_t tid1,tid2;
	if (pthread_create(&tid1, NULL, ft_listen, &conn) != 0)
	{
		perror("tid1");
		return 1;
	}
	if (pthread_create(&tid2, NULL, ft_animation, NULL) != 0)
	{
		perror("tid2");
		return 2;
	}
	pthread_join(tid1, NULL);
	pthread_join(tid2, NULL);
	if (pthread_create(&tid1, NULL, ft_animation, NULL) != 0)
	{
		perror("tid1");
		return 1;
	}
	int index = 0 ;
	while(argv[index] != NULL)
	{
		results = ft_send_all(conn.socket_fd, argv[index]);
		if (results == -1)
		{
			printf("error with sendinf the data \n");
			return 1 ;
		}
		index++;
	}
	pthread_join(tid1, NULL);
	return 0 ;
}
