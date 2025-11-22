struct crea_input {
       char nome[80];
       char password[10];
};

struct invia_input {
       int id;
       char msg[160];
};

struct leggi_input {
       int id;
       char password[10];
};

struct password_input {
       char vecchia[10];
       char nuova[10];
       int id;
};

program MAILPROG {
	version MAILVERS {
		int CREA(crea_input) = 1;
		int INVIA(invia_input) = 2;
		string LEGGI(leggi_input) = 3;
		int PASSWORD(password_input) = 4;		
	} = 1;
} = 0x20000001;
