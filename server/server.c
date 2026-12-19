#include <stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>
#include "functions.h"
int main (int argc , char **argv)
{

	if (argc == 1)
	{
		printf("less arg");
		return 1;
	}
	printf("write the address then the message after the address \n as that ./programm 192.168.1.1 'the message ...' \n");
	if (tf_check_valid_input_address (argv[1]) == -1)
	{
		printf("invalide address 'ip4'\n");
		printf("please pass the addresss as the structure above \n");
		return 1;
	}
	if (argc <= 2)
	{
		printf("less aguement then requiment !!!\n");
		return 0 ;
	}
	struct ST_connection conn ;
	pthread_t tid1, tid2;
	int results, i ;
	memset(&conn, 0 , sizeof(conn));
	conn.addr.sin_family = AF_INET ;
	conn.addr.sin_port = htons(8080);
	conn.socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	if(conn.socket_fd == -1 )
	{
		perror("socket");
		return 1 ;
	}
	results = inet_pton(AF_INET, argv[1], &conn.addr.sin_addr);
	if (results != 1)
	{
		perror("inet_pton");
		return 1 ;
	}
	if (pthread_create(&tid1, NULL, ft_connection, &conn) == -1 )
	{
		perror("tid1");
		close(conn.socket_fd);
		return 1;
	}
	if (pthread_create(&tid2, NULL, ft_animation, NULL) == -1)
	{
		perror("tid2");
		close(conn.socket_fd);
		return 1 ;
	}
	pthread_join(tid1, NULL);
	pthread_join(tid2, NULL);
	i = 2 ;
	while(argv[i] != NULL)
	{
		results = ft_send(conn.socket_fd, argv[i]);
		if (results == -1)
		{
			return 1;
		}
		results = ft_send(conn.socket_fd," ");
		if (results == -1 )
		{
			return 1;
		}

	}
	if ( i == (argc - 2))
	{
		printf("the message had been sended succassfully ! \n");
	}
	if (i != (argc -2))
	{
		printf("the message had been sended \n");
	}
	return 0 ;
}
