#!/usr/bin/perl

$stagione = {'agosto' => 'estate',
	 'aprile' => 'primavera'}; #inizializzazione a riferimento hash anonimo


$code = sub{ my $x=shift; 
	     foreach $mese (keys %$x){
			print "$mese $$x{$mese}\n";
	     };
	   };             #riferimento a subroutine anonima


&$code($stagione);        #esecuzione indiretta subroutine


