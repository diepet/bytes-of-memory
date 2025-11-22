#!/usr/bin/perl

open(VOTI, "<voti.txt");
while (<VOTI>){
	($nome, $voto) = split(" ", $_);
	$voto{$nome} += $voto;
	$numero{$nome} += 1;
}

foreach $studente (sort keys %voto){
	$numero=$numero{$studente};
	$media = $voto{$studente}/$numero;
	print "$studente ammesso con media $media\n" 
				if (($media>50)&&($numero>1));
}
