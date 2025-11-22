#!/usr/bin/perl

use Socket;

$remote_port = 30000;
$remote_host = '127.0.0.1';

# create a socket
socket(SERVER, PF_INET, SOCK_STREAM, getprotobyname('tcp'));

# build the address of the remote machine
$internet_addr = inet_aton($remote_host)
    or die "Couldn't convert $remote_host into an Internet address: $!\n";
$paddr = sockaddr_in($remote_port, $internet_addr);

# connect
connect(SERVER, $paddr)
    or die "Couldn't connect to $remote_host:$remote_port: $!\n";

select((select(SERVER), $| = 1)[0]);  # enable command buffering

while($str = <>) {
    print SERVER $str or die("Server closed: $!\n");
    $str = <SERVER>;
    print $str;
}


# terminate the connection when done
close(Server);
