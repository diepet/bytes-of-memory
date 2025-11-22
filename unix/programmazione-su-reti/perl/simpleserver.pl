#!/usr/bin/perl

use Socket;

$server_port = 30000;

# make the socket
socket(SERVER, PF_INET, SOCK_STREAM, getprotobyname('tcp'));

# so we can restart our server quickly
setsockopt(SERVER, SOL_SOCKET, SO_REUSEADDR, 1);

# build up my socket address
$my_addr = sockaddr_in($server_port, INADDR_ANY);
bind(SERVER, $my_addr)
    or die "Couldn't bind to port $server_port: $!\n";

# establish a queue for incoming connections
listen(SERVER, SOMAXCONN)
    or die "Couldn't listen on port $server_port: $!\n";

accept(NEW_CLIENT, SERVER);

select((select(NEW_CLIENT), $| = 1)[0]);  # enable command buffering
select((select(ALIAS), $| = 1)[0]);  # enable command buffering

$fd = fileno(NEW_CLIENT);
open(ALIAS, "+>&=$fd");


while($str = <ALIAS>) {
    print ALIAS $str;
}

#while($str = <NEW_CLIENT>) {
#    print NEW_CLIENT $str;
#}

#print NEW_CLIENT $str while($str = <NEW_CLIENT>);

# accept and process connections
#while (accept(Client, Server)) {
    # do something with new Client connection
#}

close(SERVER);



