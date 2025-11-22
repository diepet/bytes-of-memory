#!/usr/bin/perl 

use IO::Socket::INET;
use strict;

my $proxy_port = 30025;
my $server_port = 25;
my $MAXCONN = 10;

my $lsn = new IO::Socket::INET(Listen => $MAXCONN, LocalPort => $proxy_port, 
			    ReuseAddr => 1);

while(1) {
    my $client = $lsn->accept;

    print "Proxy SMTP: Connection by ", $client->peerhost, 
    " from its port ", $client->peerport, " accepted\n";
    
    my $server = IO::Socket::INET->new(PeerAddr => 'localhost',
                                       PeerPort => $server_port,
                                       Proto    => "tcp",
                                       Type     => SOCK_STREAM)
        or die "Couldn't connect to localhost:$server_port : $@\n";

    open(FW, ">log.txt") or die "Couldn't open file\n";

    select((select($client), $| = 1)[0]);
    select((select($server), $| = 1)[0]);

    my $cli_fd = fileno($client);
    my $ser_fd = fileno($server);
    my $rsetin = '';
    vec($rsetin, $cli_fd, 1) = 1;
    vec($rsetin, $ser_fd, 1) = 1;    
    my $rsetout;
    my $str;

    while(1) {
	select($rsetout = $rsetin, undef, undef, undef);

	if(vec($rsetout, $cli_fd, 1)) {
	    if($str = <$client>) {
		print $server $str;
		print "client --> $str";
		print FW "client --> $str";
	    } else {
		shutdown($client, 0); # close readble of client socket
		shutdown($server, 1); # close writable of server socket
		while($str = <$server>) {
		    print "server --> $str";
		    print FW "server --> $str";
		    print $client $str;		    
		}
		last;
	    }
	}
	if(vec($rsetout, $ser_fd, 1)) {
	    if($str = <$server>) {
		print $client $str;
		print "server --> $str";
		print FW "server --> $str";
	    } else {
		shutdown($server, 0); # close readble of server socket
		shutdown($client, 1); # close writable of client socket
		while($str = <$client>) {
		    print "client --> $str";
		    print FW "client --> $str";
		    print $server $str;		    
		}
		last;
	    }
	}
    }

    print "Proxy SMTP: Connection by ", $client->peerhost, 
    " from its port ", $client->peerport, " closed\n";
    close $client;
    close $server;
    close FW;
}


