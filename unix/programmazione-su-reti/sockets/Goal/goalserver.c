#include "myfunc.h"
#include "clientlist.h"
#include "goal.h"
#include "goalserver.h"

struct match {
    int ID_team1;
    int ID_team2;
    int goals1;
    int goals2;
} match;

char **LoadTeams(char *filename, int *len);
struct match *InitMatches(int n);
client_list *InitClientsLists(int n);
void StartServer(char **teams, int n, struct match *matches, 
		 client_list *allclients, int cronsock, int usersock);
int GetCronistData(char *buffer, int bytes, char *team1, char *team2, 
		   int *gol1, int *gol2);
int GetUserData(char *buffer, int bytes, char *data);
int AddMatch(int id_team1, int id_team2, struct match *matches, int n);
int IDTeam(char *teamname, char **teams, int len);
int GiveMeIDMatch(int id_team, struct match *matches, int n);
void FreeTeams(char **teams, int len);
int sgets(char *string, int startpos, char *line);

int main(int argc, char *argv[])
{
    char *filename;
    char **teams;
    struct match *matches;
    client_list *allclients;
    int n;
    int cronsock, usersock;
    struct sockaddr_in servaddr;

    if(argc == 1)
	filename = FILETEAMS;
    else if(argc == 2) 
	filename = argv[1];
    else {
	printf("GOAL SERVER\n");
	printf("Usage: %s <file teams>\n", argv[0]);
	exit(0);
    }

    teams = LoadTeams(filename, &n);
    matches = InitMatches(n / 2);
    allclients = InitClientsLists(n / 2);

    cronsock = Socket(AF_INET, SOCK_DGRAM, 0);
    usersock = Socket(AF_INET, SOCK_DGRAM, 0);
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    servaddr.sin_port = htons(GOAL_CRONIST_PORT);
    Bind(cronsock, (struct sockaddr *) &servaddr, sizeof(servaddr));

    servaddr.sin_port = htons(GOAL_USER_PORT);
    Bind(usersock, (struct sockaddr *) &servaddr, sizeof(servaddr));

    StartServer(teams, n, matches, allclients, cronsock, usersock);

    close(cronsock);
    close(usersock);
    FreeTeams(teams, n);
    free(matches);
    free(allclients);
}

char **LoadTeams(char *filename, int *len)
{
    FILE *fp;
    char **teams;
    char team[MAXLINE];
    int teamlen;
    int i;

    if( (fp = fopen(filename, "rb")) == NULL)
	err_quit("Error:File %s not existing", filename);

    *len = 0;
    while(fgets(team, MAXLINE, fp) != NULL) (*len)++;

    if((teams = malloc(sizeof(char *) * (*len))) == NULL)
	err_sys("malloc error");

    fseek(fp, 0, SEEK_SET);

    i = 0;
    while(fgets(team, MAXLINE, fp) != NULL) {
	teamlen = strlen(team);
	team[teamlen - 1] = '\0';
	if((teams[i] = malloc(sizeof(char) * teamlen)) == NULL)
	    err_sys("malloc error");
	strcpy(teams[i++], team);
    }

    return teams;
}

struct match *InitMatches(int n)
{
    struct match *matches;
    int i;

    if((matches = malloc(sizeof(struct match) * n)) == NULL)
	err_quit("malloc error");

    bzero(matches, sizeof(struct match) * n);
    for(i=0; i<n; i++) 
	matches[i].ID_team1 = matches[i].ID_team2 = -1;
    
    return matches;
}

client_list *InitClientsLists(int n)
{
    client_list *allclients;
    int i;

    if((allclients = malloc(sizeof(client_list) * n)) == NULL)
	err_quit("malloc error");

    for(i=0; i<n; i++) 
	InitList(allclients[i]);
    
    return allclients;
}

void StartServer(char **teams, int n, struct match *matches, 
		 client_list *allclients, int cronsock, int usersock)
{
    fd_set fds;
    int terminated = 0;
    int n_matches = n / 2;
    int maxfd = ((cronsock > usersock) ? cronsock : usersock) + 1;
    char buffer[MAXLINE];
    struct sockaddr_in cliaddr;
    int bytes;
    int len;
    int type;
    char team1[MAXLINE], team2[MAXLINE];
    int gol1, gol2;
    int id_team1, id_team2;
    int id_match;

    FD_SET(cronsock, &fds);
    FD_SET(usersock, &fds);

    while(terminated < n_matches) {
	if(select(maxfd, &fds, NULL, NULL, NULL) == -1)
	    err_sys("select error");
	if(FD_ISSET(cronsock, &fds)) {
	    len = sizeof(cliaddr);
	    bytes = Recvfrom(cronsock, buffer, MAXLINE, 0, (SA *) &cliaddr, &len);
	    type = GetCronistData(buffer, bytes, team1, team2, &gol1, &gol2);
	    switch(type) {
		case CR_WAIT  : id_team1 = IDTeam(team1, teams, n);
		                id_team2 = IDTeam(team2, teams, n);
				if(id_team1 == -1 || id_team2 == -1)
				    err_quit("wrong team of cronist");
				id_match = AddMatch(id_team1, id_team2, matches, n_matches);
				if(id_match >= 0)
				    sprintf(buffer, "%d\n", id_match);
				else if(id_match == -1)
				    sprintf(buffer, "%s", ALREADY_PRESENT);
				else err_quit("list full");
				Sendto(cronsock, buffer, strlen(buffer), 0,
				       (SA *) &cliaddr, len);				    
		                break;
		case CR_START : 
		case CR_UPDATE:
		case CR_END   : id_match = atoi(team1);
		                matches[id_match].goals1 = gol1;
				matches[id_match].goals2 = gol2;
				if(type == CR_START) type = GL_START;
				else if(type == CR_UPDATE) type = GL_UPDATE;
				else type = GL_END;
		                sprintf(buffer, "%d\n%s - %s  %d-%d\n", type,
					teams[matches[id_match].ID_team1],
					teams[matches[id_match].ID_team2],
					matches[id_match].goals1,
					matches[id_match].goals2);
				SendToClients(usersock, allclients[id_match], buffer,
					      strlen(buffer));
		                break;
		default       : err_quit("cronist datagram type unknown");
	    }
	} else FD_SET(cronsock, &fds);
	if(FD_ISSET(usersock, &fds)) {
	    len = sizeof(cliaddr);
	    bytes = Recvfrom(usersock, buffer, MAXLINE, 0, (SA *) &cliaddr, &len);
	    type = GetUserData(buffer, bytes, team1);
	    switch(type) {
		case US_CONNECT   : if((id_team1 = IDTeam(team1, teams, n)) != -1) {
					id_match = GiveMeIDMatch(id_team1, matches, 
								 n_matches);
					if(id_match != -1) {
					    sprintf(buffer, "%d\n%s - %s  %d-%d\n", id_match,
						    teams[matches[id_match].ID_team1],
						    teams[matches[id_match].ID_team2],
						    matches[id_match].goals1,
						    matches[id_match].goals2);
					    InsertClient(allclients[id_match], &cliaddr);
					} else sprintf(buffer, "%s", RETRY_LATER);
					Sendto(usersock, buffer, strlen(buffer),
					       0, (SA *) &cliaddr, len);
					
		                    } else {
		                        Sendto(usersock, WRONG_TEAM, strlen(WRONG_TEAM),
					       0, (SA *) &cliaddr, len);

		                    }				    
		                    break;
		case US_UPDATE    : 
		                    break;
		case US_DISCONN   :
		                    break;
		case US_DISCONALL :
		                    break;
		case US_GIVEMERES :
		                    break;
		default       : err_quit("user datagram type unknown");
	    }
	} else FD_SET(usersock, &fds);
    }
}

int GetCronistData(char *buffer, int bytes, char *team1, char *team2, 
		   int *gol1, int *gol2)
{
    char temp[64];
    int pos = 0;
    int type;

    pos = sgets(buffer, pos, temp);
    type = atoi(temp);
    pos = sgets(buffer, pos, team1);
    pos = sgets(buffer, pos, team2);
    pos = sgets(buffer, pos, temp);
    *gol1 = atoi(temp);
    pos = sgets(buffer, pos, temp);
    *gol2 = atoi(temp);
    return type;
}

int GetUserData(char *buffer, int bytes, char *data)
{
    char temp[64];
    int pos = 0;
    int type;

    pos = sgets(buffer, pos, temp);
    type = atoi(temp);
    pos = sgets(buffer, pos, data);
    return type;
}

int AddMatch(int id_team1, int id_team2, struct match *matches, int n)
{
    int i;

    for(i=0; i<n; i++) {
	if(id_team1 == matches[i].ID_team1 ||
	   id_team1 == matches[i].ID_team2 ||
	   id_team2 == matches[i].ID_team1 ||
	   id_team2 == matches[i].ID_team2)
	    return -1; //already present
    }
    for(i=0; i<n; i++)
	if(matches[i].ID_team1 == -1) {
	    matches[i].ID_team1 = id_team1;
	    matches[i].ID_team2 = id_team2;
	    return i;
	}
    return -2; // list full
}

int IDTeam(char *teamname, char **teams, int len)
{
    int i;

    for(i=0; i<len; i++)
	if(strcasecmp(teamname, teams[i]) == 0)
	    return i;
 
    return -1;
}

int GiveMeIDMatch(int id_team, struct match *matches, int n)
{
    int i;

    for(i=0; i<n; i++) {
	if(id_team == matches[i].ID_team1 ||
	   id_team == matches[i].ID_team2)
	    return i;
    }
    return -1;
}

void FreeTeams(char **teams, int len)
{
    int i;

    for(i=0; i<len; i++) {
	free(teams[i]);
    }
    free(teams);
}

int sgets(char *string, int startpos, char *line)
{
    int i = 0;

    while(string[startpos + i] != '\n' && string[startpos + i] != '\0') {
	line[i++] = string[startpos + i];
    }
    line[i] = '\0';
    if(string[startpos + i] == '\n') return startpos + i + 1;
    else -1;
}
