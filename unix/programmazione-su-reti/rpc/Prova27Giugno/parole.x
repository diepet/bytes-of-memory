const MAXLEN = 21;

typedef char parola_t[MAXLEN];

struct nodo_t {
       parola_t parola;
       int count;
       nodo_t *next;
};

program PAROLEPROG {
	version PAROLEVERS {
		int ADD(parola_t) = 1;
		int SEARCH(parola_t) = 2;
		int REMOVE(parola_t) = 3;
		nodo_t DUMP(void) = 4;
	} = 1;
} = 0x20000001;
