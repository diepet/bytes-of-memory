#!/usr/bin/perl

@vocali = ('a','e','i');   			#creo una lista
print "Pos 0 ==> $vocali[0]\n";			#accedo ad un elemento
$vocali[4] = 'u';	 			#aggiungo un elemento
						#la lista cresce senza dovere
						#allocare spazio
					
for($i=0;$i<@vocali;$i++){			#in contesto scalare lista ha
 print "$i $vocali[$i]\n";               	#valore numero di elementi
}

@gruppo = qw(Crosby Still Nash Young);		#qw sta per quoted words
print 'Num Comp: ', scalar(@gruppo), "\n";	#forziamo contesto scalare 
print "Gruppo @gruppo \n";			#concatena e stampa tutti gli 
						#elementi della lista

$#gruppo--;					#decremento la lunghezza della
						#della lista 
print 'Num Comp ', scalar(@gruppo), "\n";
print "Gruppo @gruppo \n";		
