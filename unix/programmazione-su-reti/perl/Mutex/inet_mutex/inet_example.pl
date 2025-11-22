#!/usr/bin/perl

use InetMutex;

# ENTRY
$handle = Lock('ciao');

# SEZIONE CRITICA

print "Sono $$ appena entrato in sezione critica\n";

print "Sono $$ in sezione critica!!!\n";
select(undef, undef, undef, rand(3));

print "Sono $$ ora esco dalla sezione critica\n";

# EXIT
Unlock($handle);



