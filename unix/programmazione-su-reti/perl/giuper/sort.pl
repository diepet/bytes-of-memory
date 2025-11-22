#!/usr/bin/perl

$, = ' ';
@stud = ('Rossi',   'Verdi',  'Bianchi'); 
@prof = ('Poretti', 'Baglio', 'Storti');
print "Array stud non crescente: " , sort {$b cmp $a} @stud;  #non crescente
print  "\n"; 
print "Array prof non decrescente: " , sort {$a cmp $b} @prof; #non decrescente
print  "\n";
