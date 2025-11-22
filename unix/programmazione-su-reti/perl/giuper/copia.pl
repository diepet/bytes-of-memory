#!/usr/bin/perl
#esempio per operazione di input/output
#slide Copia di un file

open (INP, "<orig");		#apri un file in lettura
open (OUT, ">copia");		#apri un file in scrittura
while ($linea = <INP>){		#contesto scalare <> restituisce la 
				#prossima linea
	print OUT $linea;	#operazione di output su file
}
close INP; close OUT;
