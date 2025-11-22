#/usr/bin/perl

$separatore = '#';

$attrondisk = ['VotoCompito1', 'VotoCompito2','Matricola','Nome','Cognome'];
$attroutput = ['Matricola','Nome', 'Cognome', 'VotoCompito2','VotoCompito1'];
$chiavi     = ['Matricola', 'Cognome', ['Cognome','Nome'] ];

open (DB, "master.txt");

while(<DB>){	#per ogni linea del file input
	chomp;
	@current = split($separatore, $_);
	foreach $attr (@$attrondisk){		
		$$attr = shift(@current);
	}

	foreach $chiavi (@$chiavi){
		$nomedb = costruisci_nome_db($chiavi);
		$key    = fai_chiave($chiavi);
		print "key $key db $nomedb\n";
		$$nomedb{$key}=$_;
	}
}


while(1){
	print "\nRicerche disponibili ", stampa_array($chiavi);
	$db = <>;
	chomp $db;
	$nome_db = costruisci_nome_db($chiavi->[$db]);
	$chiave  = chiedi_chiave($chiavi->[$db]);
	$value = $$nome_db{$chiave};
	

	
	@requested = split($separatore, $value);
	foreach $attr (@$attrondisk){
		$$attr = shift(@requested);
	}

	foreach $attr (@$attroutput){
		print "$attr: $$attr\n";
	}

}


sub stampa_array
{

	$ref = shift; 				#shift di default opera su @_
	
	foreach $field (@$ref){
		if (ref($field)){
			print "(";
			&stampa_array($field);
			print ") ";
		}
		else {
			print(" $field ");
		}
	}
}

sub costruisci_nome_db
{

	$field = shift; 			
	
	if (not ref($field)){
		return $field;
	}
	else {
		$result="";
	 	foreach $f (@$field){
			$result .= $f;
		}
		return $result;
 		
	}
}

sub fai_chiave
{

	$field = shift; 			
	
	if (not ref($field)){
		return $$field;
	}
	else {
		$result="";
	 	foreach $f (@$field){
			$result .= $$f;
		}
		return $result;
 		
	}
}

sub chiedi_chiave
{

	my $field = shift; 			
	my $val, $result;
	
	if (not ref($field)){
		print"$field:  ";
		$val = <>;
		chomp $val;
		return $val;
	}

	$result="";
 	foreach $f (@$field){
		print"$f:  ";
		$val = <>;
		chomp $val;
		$result .= $val;
	}
	return $result;
 		
}

