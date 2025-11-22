package InetMutex;
use     Exporter;
use     IO::Socket::INET;

# InetMutex.pm
# ------------
#
# Funzioni per la mutua esclusione tra vari processi in rete
# tramite il server inet_mutex.pl.
#
# Lock(ACCESS_WORD, SERVER_ADDRESS, SERVER_PORT)
# ----------------------------------------------
# Richiesta di accesso ad una sezione critica o ad una risorsa condivisa 
# in base alla parola d'accesso indicata da ACCESS_WORD, sul server che 
# risiede all'indirizzo specificato da SERVER_ADDRESS, in ascolta sulla 
# porta specificata da SERVER_PORT.
# La funzione restituisce un handle per la chiusura della connessione, e
# quindi liberare l'esecuzione della sezione critica o l'accesso alla 
# risorsa condivisa, che DEVE essere memorizzato per poterlo passare in 
# seguito alla funzione Unlock.
#
# Se non vengono specificati SERVER_ADDRESS e SERVER_PORT di default si
# connette al server all'indirizzo 127.0.0.1 sulla porta 30000.
#
# Esempi:
#
# $client = Lock('dati.txt');
# $client = Lock('dati.txt', '192.168.205.4', 31000);
#
#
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

my $_default_server = '127.0.0.1';
my $_default_port = 30000;

sub Lock {
    my $access_word;
    my $server;
    my $port;
    ($access_word, $server, $port) = @_;
    $server = $server || $_default_server;
    $port = $port || $_default_port;

    my $socket = IO::Socket::INET->new(PeerAddr => $server,
				       PeerPort => $port,
				       Proto    => "tcp",
				       Type     => SOCK_STREAM)
	or die "Couldn't connect to $server:$_port : $@\n";
    
    print $socket "$access_word\n";
    <$socket> or die "Error:Connection to mutex server closed.\n";
    
    return $socket;
}

sub Unlock {
    my $socket = shift;
    close($socket);
}

1;

