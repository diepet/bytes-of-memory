#!/usr/bin/perl

{ 
    @variabili = ('nome', 'cognome', 'eta');
    
    foreach $variabile (@variabili) {
	$$variabile = 'x';
    }
    
    my_func(@variabili);
    
    print "\n";

    foreach $variabile (@variabili) {
	print "MAIN:\$$variabile = $$variabile\n";
    }
}


###############################################################

sub my_func {
    @temp = map { $$_ } @variabili;


    foreach $variabile (@variabili) {
	our $$variabile = 'y';
    }
    foreach $variabile (@variabili) {
	print "SUBFUNC:\$$variabile = $$variabile\n";
    }

    map { $$_ = shift @temp } @variabili;

}

###############################################################













