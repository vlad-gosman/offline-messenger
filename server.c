#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 2721

extern int errno;

int isOn[100];
char globalUsername[255];

char *conv_addr(struct sockaddr_in address)
{
  static char str[25];
  char port[7];

  strcpy(str, inet_ntoa(address.sin_addr));
  bzero(port, 7);
  sprintf(port, ":%d", ntohs(address.sin_port));
  strcat(str, port);
  return (str);
}

int main()
{
  struct sockaddr_in server;
  struct sockaddr_in from;
  char msg[100];
  char msgrasp[100] = " ";
  int sd;

  if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
  {
    perror("[server]Eroare la socket().\n");
    return errno;
  }

  bzero(&server, sizeof(server));
  bzero(&from, sizeof(from));

  server.sin_family = AF_INET;
  server.sin_addr.s_addr = htonl(INADDR_ANY);
  server.sin_port = htons(PORT);

  /* atasam socketul */
  if (bind(sd, (struct sockaddr *)&server, sizeof(struct sockaddr)) == -1)
  {
    perror("[server]Eroare la bind().\n");
    return errno;
  }

  /* punem serverul sa asculte daca vin clienti sa se conecteze */
  if (listen(sd, 1) == -1)
  {
    perror("[server]Eroare la listen().\n");
    return errno;
  }

  while (1)
  {
    int client;
    int length = sizeof(from);

    printf("[server]Asteptam la portul %d...\n", PORT);
    fflush(stdout);

    client = accept(sd, (struct sockaddr *)&from, &length);

    if (client < 0)
    {
      perror("[server]Eroare la accept().\n");
      continue;
    }

    int pid;
    if ((pid = fork()) == -1)
    {
      close(client);
      continue;
    }
    else if (pid > 0)
    {
      // parinte
      close(client);
      continue;
    }
    else if (pid == 0)
    {
      // copil
      close(sd);

      bzero(msg, 100);
      printf("[server]Asteptam mesajul...\n");
      printf("CLIENT: %d\n", client);
      fflush(stdout);

      while (1)
      {
        if (Commands(client) == 0)
        {
          printf("[Server O-M]  S-a deconectat clientul cu descriptorul %d.\n", client);
          fflush(stdout);
          close(client);
        }
      }

      printf("[server]Mesajul a fost receptionat...%s\n", msg);
    }
  }
}

char *getPassword(char *command)
{
  removeID(command);
  int i = 0;
  while (command[i] != ':')
  {
    strcpy(command + i, command + i + 1);
  }
  printf("FINAL PASSWORD: %s\n", command);
  return command;
}

void removeSender(char *name, int lengthOfName)
{
  int i = 0;
  while (name[i] != '|')
    i++;
  strcpy(name + i, name + i + 1);

  while (lengthOfName)
  {
    strcpy(name + i, name + i + 1);
    lengthOfName--;
  }
}
void removeID(char *name)
{
  int i = 0;
  while (name[i] != '|')
    i++;
  strcpy(name + i, name + i + 1);
  strcpy(name + i, name + i + 1);
}
void removeMessageFromCommand(char *command)
{
  int i = 0;
  while (command[i] != ':')
    i++;
  while (command[i + 1] != '\0')
    strcpy(command + i, command + i + 1);
}
char *getName(char *command)
{
  int i = 0;
  while (command[i] != ':')
  {
    strcpy(command + i, command + i + 1);
  }
  strcpy(command + i, command + i + 1);
  return command;
}
char *getNameWithoutPassword(char *command)
{
  int i = 0;
  while (command[i] != ':')
  {
    strcpy(command + i, command + i + 1);
  }
  strcpy(command + i, command + i + 1);
  removePassword(command);
  return command;
}

void removePassword(char *command)
{
  int i = 0;
  while (command[i] != ':')
  {
    i++;
  }
  strcpy(command + i, command + i + 1);
  while (command[i] != '\0')
  {
    strcpy(command + i, command + i + 1);
  }
}

char *getMailID(char *command)
{
  int i = 0;
  while (command[i] != ':')
  {
    strcpy(command + i, command + i + 1);
  }
  strcpy(command + i, command + i + 1);

  return command;
}

char *getUserID(char *name)
{
  int i = 0;
  while (name[i] != '|')
  {
    strcpy(name + i, name + i + 1);
  }
  strcpy(name + i, name + i + 1);
  return name;
}

char *getSender(char *name) //Same with GetUserID
{
  int i = 0;
  while (name[i] != '|')
  {
    strcpy(name + i, name + i + 1);
  }
  strcpy(name + i, name + i + 1);
  return name;
}

char *getMessage(char *command)
{
  int i = 0;
  getName(command);
  getName(command);
  return command;
}

int verifyLogin(char *user)
{
  int allow = 0;
  FILE *f = fopen("users.txt", "r");
  if (f == NULL)
  {
    printf("Error file");
    return 2;
  }
  char username[50], rezerva[50];
  while (fgets(username, sizeof(username), f) != NULL)
  {
    username[strlen(username) - 1] = '\0';
    strcpy(rezerva, username);

    removeID(username);
    removePassword(username);

    char *userID = getUserID(rezerva);
    int uID;
    sscanf(userID, "%d", &uID);
    if (strcmp(user, username) == 0)
      return uID;
  }
  return 0;
}

int verifyLoginWithpassword(char *user, char *password)
{
  int allow = 0;
  FILE *f = fopen("users.txt", "r");
  if (f == NULL)
  {
    printf("Error file");
    return 2;
  }
  char username[50], rezerva[50], passwordAux[50];
  while (fgets(username, sizeof(username), f) != NULL)
  {
    username[strlen(username) - 1] = '\0';
    strcpy(rezerva, username);
    strcpy(passwordAux, username);

    removeID(username);
    removePassword(username);

    char *userID = getUserID(rezerva);
    char *password = getPassword(passwordAux);
    removeID(password);
    int uID;
    sscanf(userID, "%d", &uID);
    if (strcmp(user, username) == 0 && strcmp(password, getPassword))
      return uID;
  }
  return 0;
}

int searchUser(char *name)
{
  char auxName[50];
  strcpy(auxName, name);

  removePassword(auxName);
  FILE *f = fopen("users.txt", "r");
  if (f == NULL)
  {
    printf("Error file");
    return 2;
  }
  char username[50];
  while (fgets(username, sizeof(username), f) != NULL)
  {
    username[strlen(username) - 1] = '\0';
    removeID(username);
    if (strcmp(auxName, username) == 0)
    {
      return 1;
    }
  }
  return 0;
}

int nrOfLines()
{
  int nr = 0;
  FILE *f = fopen("users.txt", "r");
  char chr;
  for (chr = getc(f); chr != EOF; chr = getc(f))
  {
    if (chr == '\n')
      nr++;
  }
  nr++;
  return nr;
}
int checkMails(char *name)
{
  int nr = 0;
  char makeMail[50];
  makeMail[0] = '\0';
  strcat(makeMail, "Mails/");
  strcat(makeMail, name);
  strcat(makeMail, ".txt");

  FILE *f = fopen(makeMail, "r");
  char chr;
  for (chr = getc(f); chr != EOF; chr = getc(f))
  {
    if (chr == '\n')
      nr++;
  }
  return nr;
}
void MakeMail(char *name)
{
  char mailFile[100];
  char auxName[100];
  strcpy(auxName, name);
  removePassword(auxName);
  mailFile[0] = '\0';
  strcat(mailFile, "Mails/");
  strcat(mailFile, auxName);
  strcat(mailFile, ".txt");
  FILE *m = fopen(mailFile, "w");
  printf("|%s|\n", mailFile);
  if (m != NULL)
    fclose(m);
}

void addOnlineUser(char* name) 
{
  char mailFile[100];
  char auxName[100];
  strcpy(auxName, name);
  removePassword(auxName);
  mailFile[0] = '\0';
  strcat(mailFile, "Onlines/");
  strcat(mailFile, auxName);
  strcat(mailFile, ".txt");
  FILE *m = fopen(mailFile, "w");
  if (m != NULL)
    fclose(m);
}

void removeOnlineUser(char* name) 
{
  char auxFile[50];
  auxFile[0] = '\0';
  strcpy(auxFile, name);
  strcat(auxFile, ".txt");
  
  char finalPath[100];
  finalPath[0] = '\0';
  strcat(finalPath, "Onlines/");
  strcat(finalPath, auxFile);
  printf("Online user path: %s\n", finalPath);
  remove(finalPath);
}

int isOnline(char* name) 
{
  removeID(name);
  removePassword(name);
  printf("We check if '%s' is online\n", name);

  char path[100];
  path[0] = '\0';

  strcat(path, "Onlines/");
  strcat(path, name);
  strcat(path, ".txt");

  printf("Path: %s\n", path);

  if(fopen(path, "r")) {
    printf("User online gasit %s\n", name);
    return 1;
  }
  else {
    return 0;
  }
}
int Commands(int fd)
{
  char buffer[255];
  int bytes;
  char msg[100];
  char msgrasp[3000] = " ";
  char command[255];

  bytes = read(fd, command, sizeof(buffer));
  if (bytes < 0)
  {
    perror("Eroare la read() de la client.\n");
    return 0;
  }

  bzero(msgrasp, 3000);
  if (strstr(command, "login:"))
  {
    int i = 0, userID;
    char rezerva[500];
    strcpy(rezerva, command);
    char *user = getName(command);
    user[strlen(user) - 1] = '\0';

    if (userID = verifyLogin(user))
    {
      isOn[userID] = 1;
      globalUsername[0] = '\0';
      strcpy(globalUsername, user);
      char nrOfMessages[25];

      strcat(msgrasp, "Felicitari, ");
      strcat(msgrasp, user);
      strcat(msgrasp, " te-ai autentificat cu succes!\n\n");

      addOnlineUser(user);
      if (checkMails(user))
      {
        sprintf(nrOfMessages, "%d", checkMails(user));
        strcat(msgrasp, "~~~ Ai ");
        strcat(msgrasp, nrOfMessages);
        strcat(msgrasp, " mesaj(e) no(u/i)! Foloseste mymails.\n");
      }
    }
    else
    {
      strcat(msgrasp, "Din pacate contul ");
      strcat(msgrasp, user);
      strcat(msgrasp, " nu exista in baza de date!\nFoloseste 'register:user' pentru a te inregistra!");
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if (strstr(command, "register:"))
  {
    char *name = getName(command);
    name[strlen(name) - 1] = '\0';
    printf("Test: %s\n", name);
    if (searchUser(name))
    {
      strcat(msgrasp, "Acest nume este deja luat!");
    }
    else
    {
      MakeMail(name);
      FILE *f = fopen("users.txt", "a");
      char userID[100];
      sprintf(userID, "%d", nrOfLines());
      strcat(name, "|");
      strcat(name, userID);
      strcat(name, "\n");
      fputs(name, f);
      fclose(f);

      removePassword(name);
      strcat(msgrasp, "Te-ai inregistrat cu succes!\nAcum poti folosi login:");
      strcat(msgrasp, name);
      strcat(msgrasp, "\n");
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if (strstr(command, "sendto:"))
  {
    if (globalUsername[0] == '\0')
    {
      strcat(msgrasp, "Trebuie sa fii autentificat!");
    }
    else
    {
      char commandCopy[255], mailName[50], historyName[50];
      strcpy(commandCopy, command);
      char *userName = getName(command);
      removeMessageFromCommand(userName);

      char *message = getMessage(commandCopy);

      userName[strlen(userName) - 1] = '\0';
      mailName[0] = '\0';
      historyName[0] = '\0';

      if (verifyLogin(userName) == 0)
      {
        strcat(msgrasp, "[ERROR SERVER] User inexistent! (");
        strcat(msgrasp, userName);
        strcat(msgrasp, ")\n");
      }
      else
      {
        strcat(mailName, "Mails/");
        strcat(mailName, userName);
        strcat(mailName, ".txt");

        strcat(historyName, "Mails/History/");
        strcat(historyName, userName);
        strcat(historyName, ".txt");

        FILE *f = fopen(mailName, "a");
        FILE *g = fopen(historyName, "a");
        message[strlen(message) - 1] = '\0';
        if (f && g)
        {
          strcat(message, "|");
          strcat(message, globalUsername);
          strcat(message, "\n");
          fputs(message, f);
          fclose(f);
          fputs(message, g);
          fclose(g);
          strcat(msgrasp, "[Server O-M] Mesaj trimis cu succes!\n");
        }
        else
          printf("[Server O-M] Eroare la deschiderea mail-ului %s\n", mailName);
      }
    }

    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if (strstr(command, "mymails"))
  {
    if (globalUsername[0] == '\0')
    {
      strcat(msgrasp, "Trebuie sa fii autentificat!");
    }
    else
    {
      char mailName[50], mail[255], mailRezerva[255];
      mailName[0] = '\0';
      strcat(mailName, "Mails/");
      strcat(mailName, globalUsername);
      strcat(mailName, ".txt");
      FILE *f = fopen(mailName, "r");
      if (f == NULL)
      {
        printf("Error file");
        return 2;
      }

      int nrOfMails = 0;
      char nrOfMailsInChar[10];
      while (fgets(mail, sizeof(mail), f) != NULL)
      {
        nrOfMails++;
        sprintf(nrOfMailsInChar, "%d", nrOfMails);
        mail[strlen(mail) - 1] = '\0';
        strcpy(mailRezerva, mail);
        char *sendBy = getUserID(mailRezerva);
        removeSender(mail, 11);

        if (nrOfMails == 1)
          strcat(msgrasp, "\n");
        strcat(msgrasp, nrOfMailsInChar);
        strcat(msgrasp, ". ");
        strcat(msgrasp, "Mesaj: ");
        strcat(msgrasp, mail);
        strcat(msgrasp, "(De la: ");
        strcat(msgrasp, sendBy);
        strcat(msgrasp, ")");
        strcat(msgrasp, "\n");
      }
      fclose(f);
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if (strstr(command, "myhistory"))
  {
    if (globalUsername[0] == '\0')
    {
      strcat(msgrasp, "Trebuie sa fii autentificat!");
    }
    else
    {
      char mailName[50], mail[255], mailRezerva[255];
      mailName[0] = '\0';
      strcat(mailName, "Mails/History/");
      strcat(mailName, globalUsername);
      strcat(mailName, ".txt");
      FILE *f = fopen(mailName, "r");
      if (f == NULL)
      {
        printf("Error file");
        return 2;
      }

      int nrOfMails = 0;
      char nrOfMailsInChar[10];
      while (fgets(mail, sizeof(mail), f) != NULL)
      {
        nrOfMails++;
        sprintf(nrOfMailsInChar, "%d", nrOfMails);
        mail[strlen(mail) - 1] = '\0';
        strcpy(mailRezerva, mail);
        char *sendBy = getUserID(mailRezerva);
        removeSender(mail, 11);

        if (nrOfMails == 1)
          strcat(msgrasp, "\n");
        strcat(msgrasp, nrOfMailsInChar);
        strcat(msgrasp, ". ");
        strcat(msgrasp, "Mesaj: ");
        strcat(msgrasp, mail);
        strcat(msgrasp, "(De la: ");
        strcat(msgrasp, sendBy);
        strcat(msgrasp, ")");
        strcat(msgrasp, "\n");
      }
      fclose(f);
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if(strstr(command, "who")) 
  {
    FILE *f = fopen("users.txt", "r");
    if(f == NULL) 
    {
      printf("Error file");
      return 2;
    }

    char username[100];
    while (fgets(username, sizeof(username), f) != NULL)
    {
      username[strlen(username) - 1] = '\0';
      if(isOnline(username) == 1) 
      {
        strcat(msgrasp, username);
        strcat(msgrasp, "\n");
      }
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if(strstr(command, "offlines")) {
    FILE *f = fopen("users.txt", "r");
    if(f == NULL) 
    {
      printf("Error file");
      return 2;
    }

    char username[100];
    while (fgets(username, sizeof(username), f) != NULL)
    {
      username[strlen(username) - 1] = '\0';
      if(isOnline(username) == 0) 
      {
        strcat(msgrasp, username);
        strcat(msgrasp, "\n");
      }
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  //----------------------------------------------------
  // Am incercat sa retin FD fiecarui client intr-un array, iar cand se trimite
  // un mesaj public, sa il trimita la toti clientii.
  // Nu am reusit sa-l fac functional, nu a mers retinerea in array a fiecarui client
  // Pentru fiecare client se crea un array nou (no idea)
  //----------------------------------------------------
  // if(strstr(command, "sendtoall")) {
  //   for(int i=0;i<=nrOnlineClients;i++) {
  //     strcat(msgrasp, "Mesaj global");
  //     printf("Test: %d\n", onlineClients[i]);
  //     if (bytes && write (onlineClients[i], msgrasp, bytes) < 0)
  //   {
  //     perror ("[Server O-M]  Eroare la write() catre client.\n");
  //     return 0;
  //   }
  //   }
  // }
  if (strstr(command, "reply:"))
  {
    if (globalUsername[0] == '\0')
    {
      strcat(msgrasp, "Trebuie sa fii autentificat!");
    }
    else
    {
      char commandCopy[255];
      strcpy(commandCopy, command);
      char *mailID = getMailID(command);
      removeMessageFromCommand(mailID);
      char *message = getMessage(commandCopy);

      char pathToMail[50], PathToConsignee[255], HistoryConsigneePath[255];
      //PathToCosignee = Path catre userul care a dat sendto
      //PathToMail = Path catre userul care executa comanda reply
      char mail[255], mailRezerva[255];

      pathToMail[0] = '\0';
      PathToConsignee[0] = '\0';
      HistoryConsigneePath[0] = '\0';

      int mailID_int, countMails = 0;

      strcat(pathToMail, "Mails/");
      strcat(pathToMail, globalUsername);
      strcat(pathToMail, ".txt");

      FILE *f = fopen(pathToMail, "rw");
      if (f == NULL)
      {
        printf("Error file");
        return 2;
      }

      sscanf(mailID, "%d", &mailID_int);
      while (fgets(mail, sizeof(mail), f) != NULL)
      {
        mail[strlen(mail) - 1] = '\0';
        countMails++;
        strcpy(mailRezerva, mail);
        if (countMails == mailID_int)
        {
          char *sendBy = getSender(mailRezerva);
          strcat(PathToConsignee, "Mails/");
          strcat(PathToConsignee, sendBy);
          strcat(PathToConsignee, ".txt");

          strcat(HistoryConsigneePath, "Mails/History/");
          strcat(HistoryConsigneePath, sendBy);
          strcat(HistoryConsigneePath, ".txt");

          FILE *f2 = fopen(PathToConsignee, "a");
          FILE *g = fopen(HistoryConsigneePath, "a");
          message[strlen(message) - 1] = '\0';
          if (f2 && g)
          {
            strcat(message, "|");
            strcat(message, globalUsername);
            strcat(message, "\n");
            fputs(message, f2);
            fclose(f2);
            fputs(message, g);
            fclose(g);
            strcat(msgrasp, "[Server O-M] Mesaj trimis cu succes!\n");
            //----------------------------------------------
            // Creare fisier fara linia la care se face reply
            // Sursa pentru stergerea unei linii din fisier text: https://codeforwin.org/2018/02/c-program-remove-specific-line-from-file.html
            //----------------------------------------------
            fclose(f);
            FILE *f = fopen(pathToMail, "r");

            int ctr = 0;
            char ch, str[256];
            FILE *fileptr2;
            fileptr2 = fopen("replica.txt", "w");
            rewind(f);

            char buffer[256];
            int count = 1;

            while ((fgets(buffer, 256, f)) != NULL)
            {
              if (mailID_int != count)
                fputs(buffer, fileptr2);

              count++;
            }
            fclose(f);
            fclose(fileptr2);
            remove(pathToMail);
            rename("replica.txt", pathToMail);
            break;
          }
          else
            printf("[Server O-M] Eroare la deschiderea mail-ului %s\n", PathToConsignee);
        }
      }
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  if (strstr(command, "remove:"))
  {
    if (globalUsername[0] == '\0')
    {
      strcat(msgrasp, "Trebuie sa fii autentificat!");
    }
    else
    {
      char commandCopy[255];
      strcpy(commandCopy, command);
      char *mailID = getMailID(command);

      char pathToMail[50];
      char mail[255], mailRezerva[255];

      pathToMail[0] = '\0';

      int mailID_int, countMails = 0;

      strcat(pathToMail, "Mails/");
      strcat(pathToMail, globalUsername);
      strcat(pathToMail, ".txt");

      strcat(msgrasp, "[Server O-M] Mesaj sters cu succes!\n");
      //----------------------------------------------
      // Creare fisier fara linia la care se face remove
      // Sursa pentru stergerea unei linii din fisier text: https://codeforwin.org/2018/02/c-program-remove-specific-line-from-file.html
      //----------------------------------------------
      FILE *f = fopen(pathToMail, "rw");
      if (f == NULL)
      {
        printf("Error file");
        return 2;
      }

      sscanf(mailID, "%d", &mailID_int);
      while (fgets(mail, sizeof(mail), f) != NULL)
      {
        mail[strlen(mail) - 1] = '\0';
        countMails++;
        if (countMails == mailID_int)
        {
          FILE *f = fopen(pathToMail, "r");

          int ctr = 0;
          char ch, str[256];
          FILE *fileptr2;
          fileptr2 = fopen("replica.txt", "w");
          rewind(f);

          char buffer[256];
          int count = 1;

          while ((fgets(buffer, 256, f)) != NULL)
          {
            if (mailID_int != count)
              fputs(buffer, fileptr2);

            count++;
          }
          fclose(f);
          fclose(fileptr2);
          remove(pathToMail);
          rename("replica.txt", pathToMail);
          break;
        }
      }
    }
    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  
  if(strstr(command, "deconectare")) {
    printf("QUIT");
    removeOnlineUser(globalUsername);
    strcat(msgrasp, "quit");

    if (bytes && write(fd, msgrasp, bytes) < 0)
    {
      perror("[Server O-M]  Eroare la write() catre client.\n");
      return 0;
    }
  }
  return 1;
}
