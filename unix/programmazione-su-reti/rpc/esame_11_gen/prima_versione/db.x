const MAXNRECORD = 100;
const MAXLEN = 256;

struct giocatore_t {
       char nome[MAXLEN];
       char cognome[MAXLEN];
       char ruolo[MAXLEN];
       int salario;
};

struct db_nodo_t {
       giocatore_t giocatore;
       db_nodo_t *next;
};

program DBPROG {
	version DBVERS {
		db_nodo_t NOME(string) = 1;
		db_nodo_t COGNOME(string) = 2;
		db_nodo_t RUOLO(string) = 3;
		db_nodo_t SALARIO(int) = 4;
		void AGGIUNTA(giocatore_t) = 5;
	} = 1;
} = 0x20000001;
