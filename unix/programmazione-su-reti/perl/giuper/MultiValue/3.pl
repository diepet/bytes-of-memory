#/usr/bin/perl

$separatore = '#';

@attrondisk = ('VotoCompito1', 'VotoCompito2','Matricola','Nome','Cognome');
@attroutput = ('Matricola','Nome', 'Cognome', 'VotoCompito1','VotoCompito2');
@chiavi = ('Matricola', 'Cognome');

open (DB, "master.txt");

while(<DB>){
	chomp;
	@current = split($separatore, $_);
	foreach $attr (@attrondisk){
		$$attr = shift(@current);
	}
	foreach $chiave (@chiavi){
		print "Chiave: $chiave\n";
		$$chiave{$$chiave}=$_;
	}
}


while(1){
	print "\nRicerca su @chiavi:  ";
	$db = <>;
	chomp $db;
	print "Inserire chiave     :  ";
	$chiave = <>;
	chomp $chiave;
	$value = $$db{$chiave};

	
	@requested = split($separatore, $value);
	foreach $attr (@attrondisk){
		$$attr = shift(@requested);
	}

	foreach $attr (@attroutput){
		print "$attr: $$attr\n";
	}

}


