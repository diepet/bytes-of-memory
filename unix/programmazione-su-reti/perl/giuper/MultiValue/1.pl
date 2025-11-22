#!/usr/bin/perl

$separatore = '#';
open (DB, "master.txt");
while(<DB>){
	chomp;
	@current = split($separatore, $_);
	$matricola = shift(@current);
	$db{$matricola}=join($separatore,@current);
}


while(1){
	print "Inserire numero di matricola:  ";
	$mat = <>;
	chomp $mat;
	$value = $db{$mat};
	
	@requested = split($separatore, $value);
	print "Matricola:    $mat\n";
	print "Nome:         $requested[2]\n";
	print "Cognome:      $requested[3]\n";
	print "Voto primo:   $requested[0]\n";
	print "Voto secondo: $requested[1]\n";
	print "\n";
}



