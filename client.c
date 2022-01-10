#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <signal.h>

extern int errno;
int port;

int main(int argc, char *argv[])
{
	int sd;
	struct sockaddr_in server;
	char msg[1000];

	port = 2721;

	if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
	{
		perror("[Client O-M] Eroare la socket().");
		return errno;
	}

	server.sin_family = AF_INET;
	server.sin_addr.s_addr = inet_addr("0.0.0.0");
	server.sin_port = htons(port);

	//Conectarea la serverul Offline Messenger
	if (connect(sd, (struct sockaddr *)&server, sizeof(struct sockaddr)) == -1)
	{
		perror("[Client O-M] Eroare la conectarea la server");
		return errno;
	}

	printf("Salut si bine ai venit! Inainte de toate, te rugam sa te autentifici sau sa te inregistrezi!\n");
	printf("Foloseste formula 'login:nume' pentru a te autentifica in cont!\n");
	printf("Foloseste formula 'register:user' pentru a-ti crea un cont!\n");
	printf("Pentru e iesi, foloseste quit\n\n");

	int fiu, pip[2];
	pipe(pip);

	if (fiu = fork())
	{
		close(pip[1]);
		while (1)
		{
			bzero(msg, 1000);
			fflush(stdout);
			read(0, msg, 1000);

			// if (strstr(msg, "quit") != NULL)
			// {
			// 	close(sd);
			// 	exit(1);
			// }
			if (strstr(msg, "help") != NULL)
			{
				printf("\n\n ----------------------- COMENZI UTILE ----------------------- \n");
				printf("register:<username> - inregistrare pe server.\n");
				printf("login:<usernmame> - autentificare pe server cu un cont existent.\n");
				printf("sendto:<user_destinatar>:<mesaj> - trimite un mesaj privat.\n");
				printf("mymails - vezi mesajele noi primite.\n");
				printf("myhistory - vezi istoricul mesajelor primite.\n");
				printf("reply:<id_mesaj>:<mesaj_raspuns> - raspunde la un mesaj primit\n");
				printf("remove:<id_mesaj> - sterge un mesaj\n");
				printf("who - vezi cine este online.\n");
				printf("offlines - vezi cine este offline.\n");
				printf("quit - paraseste serverul.\n");
				printf("------------------------------------------------------------------\n\n\n");
			}
			else
			{
				if (write(sd, msg, 1000) <= 0)
				{
					perror("[client]Eroare la write() spre server.\n");
					return errno;
				}
			}
		}
	}
	else
	{
		close(pip[0]);
		while (1)
		{
			bzero(msg, 1000);
			if (read(sd, msg, 1000) < 0)
			{
				perror("[client]Eroare la read() de la server.\n");
				return errno;
			}
			printf("\n%s\n", msg);

			if(strstr(msg, "quit")) {
				close(sd);
				printf("Te-ai deconectat!");
				exit(0);
			}

			if (write(pip[1], msg, strlen(msg)) < 0)
				perror("Eroare la write\n");
		}
	}
}