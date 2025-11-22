#!/usr/bin/perl 

use IO::Socket::INET;

$server_port = 30000;
$MAXCONN = 10;

$lsn = new IO::Socket::INET(Listen => $MAXCONN, LocalPort => $server_port, 
			    ReuseAddr => 1);

$fd_lsn = fileno($lsn);

$rsetin = '';
vec($rsetin, $fd_lsn, 1) = 1;
%connected = ();

while(1) {
    $nfound = select($rsetout = $rsetin, undef, undef, undef);
    if(vec($rsetout, $fd_lsn, 1)) {

	my $new_cli = $lsn->accept;

	print "Echo Server Perl: Connection by ", $new_cli->peerhost, 
	      " from its port ", $new_cli->peerport, " accepted\n";
	
	my $fd_new_cli = fileno($new_cli);
	$connected{$fd_new_cli} = $new_cli;
	vec($rsetin, $fd_new_cli, 1) = 1;	

	$nfound--;
    }
    
    if($nfound > 0) {
	foreach my $fd_connected (keys %connected) {
	    if(vec($rsetout, $fd_connected, 1)) { #se $fd_connected è leggibile
		my $client = $connected{$fd_connected};	
	
		my $received;
		if($received = <$client>) {
		    print $client $received;
		} else {
		    print "Echo Server Perl: Connection by ", 
		           $client->peerhost, " from its port ", 
		           $client->peerport, " closed\n";
		    close $client;
		    delete $connected{$fd_conneted};
		    vec($rsetin, $fd_connected, 1) = 0;
		}
	    }
	}
    }
}
