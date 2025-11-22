#/usr/bin/perl

$separatore = '#';

@attrondisk = ('Matricola','VotoCompito1', 'VotoCompito2','Nome','Cognome');
@attroutput = ('Matricola','Nome', 'Cognome', 'VotoCompito2','VotoCompito1');
@attroutput = ('Nome', 'Cognome');

open (DB, "master.txt");

while(<DB>){
	chomp;
	@current = split($separatore, $_);
	foreach $attr (@attrondisk){
		$$attr = shift(@current);
	}
	$db{$Matricola}=$_;
}


while(1){
	print "\nInserire numero di matricola:  ";
	$mat = <>;
	chomp $mat;
	$value = $db{$mat};

	
	@requested = split($separatore, $value);
	foreach $attr (@attrondisk){
		$$attr = shift(@requested);
	}

	foreach $attr (@attroutput){
		print "$attr: $$attr\n";
	}

}


