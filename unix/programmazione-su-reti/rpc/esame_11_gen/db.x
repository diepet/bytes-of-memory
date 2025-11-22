const MAXNRECORD = 100;
const MAXLEN = 256;

typedef char stringa[MAXLEN];

struct giocatore_t {
       stringa nome;
       stringa cognome;
       stringa ruolo;
       int salario;
};

struct db_nodo_t {
       giocatore_t giocatore;
       db_nodo_t *next;
};

program DBPROG {
	version DBVERS {
		db_nodo_t NOME(stringa) = 1;
		db_nodo_t COGNOME(stringa) = 2;
		db_nodo_t RUOLO(stringa) = 3;
		db_nodo_t SALARIO(int) = 4;
		void AGGIUNTA(giocatore_t) = 5;
	} = 1;
} = 0x20000001;
