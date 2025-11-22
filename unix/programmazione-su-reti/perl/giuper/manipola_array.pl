#!/usr/bin/perl

$, = " ";  #variabile predefinita del separatore di output
@stud = ('Rossi',   'Verdi',  'Bianchi'); 
@prof = ('Poretti', 'Baglio', 'Storti');
print "Array stud: @stud\n";
print "Array prof: @prof\n";

push @stud , 'Neri';		 #aggiungo un elemento in testa
print "Array stud: @stud\n";
push (@stud, @prof);             #aggiungo una lista in testa
print "Array stud: @stud\n";
$ultimo = pop @stud;             #estraggo l'ultimo elemento
print "Array stud: @stud\n";
$primo  = shift @stud;           #estraggo il primo elemento
print "Array stud: @stud\n";
@new    = reverse @stud;         #inverto la lista
print "Array new: @new\n";
