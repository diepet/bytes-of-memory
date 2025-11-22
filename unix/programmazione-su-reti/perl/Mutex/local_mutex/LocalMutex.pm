package LocalMutex;
use     Exporter;
use     IO::Socket::UNIX;

# LocalMutex.pm
# ------------
#
# Funzioni per la mutua esclusione tra vari processi sulla stessa macchina
# tramite il server local_mutex.pl.
#
# Lock(ACCESS_WORD, FILE_FIFO)
# ----------------------------------------------
# Richiesta di accesso ad una sezione critica o ad una risorsa condivisa 
# in base alla parola d'accesso indicata da ACCESS_WORD, sul server in 
# ascolto sulla fifo specificata da FILE_FIFO.
# La funzione restituisce un handle per la chiusura della connessione, e
# quindi liberare l'esecuzione della sezione critica o l'accesso alla 
# risorsa condivisa, che DEVE essere memorizzato per poterlo passare in 
# seguito alla funzione Unlock.
#
# Se non viene specificato FILE_FIFO di default si connette al server 
# in ascolto sulla fifo /tmp/mutex.fifo.
#
# Esempi:
#
# $handle = Lock('ciao');
# $handle = Lock('dati.txt', '/tmp/file.fifo');

# Unlock(HANDLE)
# --------------
# Rilascia ad altri processi la risorsa ottenuta con una precedente chiamata
# alla funzione Lock. L'handle che viene passato ad Unlock DEVE essere 
# l'handle restituito dalla precedente chiamata alla Lock.
#
# Esempi:
#
# $handle = Lock('stampante');
#
# <SCRIVO CODICE PER L'ACCESSO ALLA STAMPANTE>
#
# Unlock($handle);
#

our @ISA       = qw(Exporter);
our @EXPORT    = qw(Lock Unlock);    # Symbols to be exported by default
our $VERSION   = 1.00;               # Version number

my $_default_mutex_fifo = '/tmp/mutex.fifo';

sub Lock {
    my $access_word;
    my $server;
    ($access_word, $server) = @_;
    $server = $server || $_default_mutex_fifo;

    my $socket = IO::Socket::UNIX->new(Peer => $server,
				       Type => SOCK_STREAM)
	or die "Couldn't connect to $server : $@\n";
    
    print $socket "$access_word\n";
    <$socket> or die "Error:Connection to mutex server closed.\n";
    
    return $socket;
}

sub Unlock {
    my $socket = shift;
    close($socket);
}

1;

