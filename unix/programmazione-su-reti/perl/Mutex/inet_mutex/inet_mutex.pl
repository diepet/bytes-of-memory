#!/usr/bin/perl

# inet_mutex.pl
# -------------
# 
# Programma server per permettere la mutua esclusione.
# Un client si collega al server passandogli una parola d'accesso. Il server
# risponde ai client, mantenendo aperta la connessione, che si collegano con
# la stessa parola d'accesso uno alla volta.
# La mutua esclusione è garantita poichè il server non risponde a un
# client finchè non chiude una connessione con un altro client, che si
# è collegato con la stessa parola d'accesso, a cui ha già mandato una 
# risposta.
# Una connessione tra un client e il server viene chiusa quando il client
# spedisce una seconda volta qualsiasi dato dopo che ha spedito al server
# la parola d'accesso. La connessione viene chiusa anche se il client non
# ha mai avuto risposta dal server.

# Uso:
# ----
# 
# inet_mutex.pl [port address]
#
# Se non viene specificata la porta di default si mette in ascolto sulla
# porta indicata dalla variabile $default_port nel codice.
#

use IO::Socket::INET;

my $default_port = 30000;
my $server_port = $ARGV[0] || $default_port;
my $MAXCONN = 10;

my $lsn = new IO::Socket::INET(Listen => $MAXCONN, LocalPort => $server_port, 
			    ReuseAddr => 1)
    or die "Couldn't make the listening server : $@\n";
    
my $fd_lsn = fileno($lsn);

my $rsetin = ''; # Maschera di bit che memorizza i f.d. cui la select
                 # deve controllare la loro leggibilità.
vec($rsetin, $fd_lsn, 1) = 1;

my @new_connected;  # Memorizza i file handle dei client appena connessi
my %cli_words = (); # Per ogni parola d'accesso memorizza quanti client hanno
                    # si sono connessi con quella parola d'accesso

my  $nfound;  # Conta il numero dei f.d. leggibili dopo una select
my $rsetout;  # Maschera di bit che memorizza i f.d. leggibili dopo una select

while(1) {
    $nfound = select($rsetout = $rsetin, undef, undef, undef);
    
    # CONTROLLO 1: Se nuovi client si connettono al server

    if(vec($rsetout, $fd_lsn, 1)) { #se fd_lsn è leggibile

	my $new_cli = $lsn->accept;

	print "Echo Server Perl: Connection by ", $new_cli->peerhost, 
	      " from its port ", $new_cli->peerport, " accepted\n";
	
	my $fd_new_cli = fileno($new_cli);
	vec($rsetin, $fd_new_cli, 1) = 1; #metto $fd_client per la select
	push @new_connected, $new_cli;

	$nfound--;
    }
    
    if($nfound > 0) {
	
	# CONTROLLO 2: Se client appena connessi inviano una parola
	#              d'accesso.
	
	# Uso del Soft Reference: la lista dei client che si collegano
	# con la stessa parola d'accesso ha il nome della parola d'accesso.
	# Cioè: @$access_word. 

	my $current_pos = 0;  # posizione del file handle corrente
	foreach my $client (@new_connected) {
	    my $fd_client = fileno($client);
	    if(vec($rsetout, $fd_client, 1)) { #se $fd_client è leggibile

		my $access_word = <$client>;

		if($access_word) {
		    chomp $access_word;
		    print $client "1\n" if(@$access_word == 0);

		    $cli_words{$access_word}++;		    
		    push @$access_word, $client;
		    vec($rsetout, $fd_client, 1) = 0;		    
		} else {
		    print "Echo Server Perl: Connection by ", 
		    $client->peerhost, " from its port ", 
		    $client->peerport, " closed\n";
		    close $client;
		    vec($rsetin, $fd_client, 1) = 0; #elimino $fd_client
		}
		splice(@new_connected, $current_pos, 1);
		last unless --$nfound;
	    } else {
		$current_pos++;
	    }
	}
    }

    if($nfound > 0) {

	# CONTROLLO 3: Se client abbandonano l'accesso

	# Uso del soft reference: come nel secondo controllo.

	foreach my $access_word (keys %cli_words) {
	    my $fd_locked = fileno($$access_word[0]);
	    my $current_pos = 0; # posizione del file handle corrente
	    foreach my $client (@$access_word) {
		my $fd_client = fileno($client);
		if(vec($rsetout, $fd_client, 1)) { #se $fd_client è leggibile
		    		    
		    print "Echo Server Perl: Connection by ", 
		    $client->peerhost, " from its port ", 
		    $client->peerport, " closed\n";
		    close $client;

		    splice(@$access_word, $current_pos, 1);
		    --$cli_words{$access_word} or
			delete $cli_words{$access_word};
		    vec($rsetin, $fd_client, 1) = 0; #elimino $fd_client
		    last unless --$nfound;
		} else {
		    $current_pos++;
		}
	    }
	    if($cli_words{$access_word}) {
		my $current_head_queue = $$access_word[0];
		my $fd_head_queue = fileno($current_head_queue);
		if($fd_locked != $fd_head_queue) {
		    print $current_head_queue "1\n";
		}			    
	    }
	}
    }
}






