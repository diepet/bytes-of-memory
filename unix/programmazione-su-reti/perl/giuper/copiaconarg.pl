#!/usr/bin/perl
#esempio per operazione di input/output
#slide Copia di un file 2

open (INP, "<$ARGV[0]");
open (OUT, ">$ARGV[1]");
while ($linea = <INP>){
	print OUT $linea;
}
close INP; close OUT;
