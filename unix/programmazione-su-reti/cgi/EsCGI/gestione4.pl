#!/usr/bin/perl
#script gestione4.pl versione deluxe con cookies e hash nel file

use CGI ':all';
use CGI::Pretty;
use SDBM_File;
use Fcntl;



#**************
#
#
# Valori di configurazione
# Cambiando questi valori si puo' modificare 
# Il comportamento dello script
#
#
#**************

#attributi delle celle della tabella
#ogni riga ha una cella di destra ed una di sinistra
$right= {-width    => '30%', 
         -bgcolor  => '#c2c2c2',
         -align    => 'right'};

$left= {-width    => '70%', 
        -bgcolor  => '#c2c2c2',
        -align    => 'left'};

#elenco dei campi textfield
@campi_text  = ('Nome' , 'Cognome', 'Matricola', 'Esame');

# elenco dei campi popup
# per ogni campo e' riportato un puntatore ad array contenente 
# il nome del campo 
# un puntatore ad array dei valori
# il valore di default

$colori_array = ['','white', 'yellow', 'green', 'lightblue'];
$voti_array   = ['18', '19', '20', '21', '22', '23', '24', '25', '26', '27', '28', '29', '30'];

@campi_popup     =(['Voto', $voti_array, '18'], ['Colore', $colori_array, '']);
@campi_richiesti =('Nome' , 'Cognome', 'Matricola', 'Esame', 'Voto');

#elenco dei campi che costituiscono la chiave 
#i campi sono separati da #
@campi_chiave =('Nome' , 'Cognome');
#elenco dei campi che costituiscono il valore
#i campi sono separati da #
@campi_valore =('Matricola', 'Esame', 'Voto');



#Determino il colore corrente
$colore = param('Colore') || cookie('Colore') || 'white';
$cookie = cookie(
		-name  => 'Colore',
		-value => $colore,
	        -expires => '+3d');


print header(-cookie=>$cookie);

print start_html(-title=>'Registrazione esami',
		 -bgcolor=>$colore);


print h1('Registrazione esami');
print p;

#se manca un campo richiesto stampo la forma e ricomincio
foreach $campo (@campi_richiesti){
	next if param($campo); #vedo se i campi per la chiave sono presenti
	foreach $query (@campi_chiave){	
		next if param($query);
		&genera_form; #manca un campo per formare la chiave
		print end_html;
		exit;
	} #manca un campo ma ci sono tutti i campi_chiave
	#costruisco la chiave
	$chiave = '';
	foreach $variabile (@campi_chiave){
		if ($chiave eq ''){
			$chiave = param($variabile);
		} else {
			$chiave = $chiave . "#" . param($variabile);
		}
	}
	stampa_valori($chiave);
	return;

}#ci sono tutti i campi
	
&registra    if     param();   
&genera_form unless param();


print end_html;

sub genera_form
{
	print startform(-method=>'GET', 
			-name=> 'registra' );

	print table({-border	       =>'0', 
		     -align	       =>'center',
		     -cellpadding      =>'4',
		     -cellspacing      =>'3',
		     -width            =>'50%'}); 

	#scrivo tutti i campi text
	foreach $campo (@campi_text) {
		print TR(riga_text($campo));

	}

	#scrivo tutti i campi popup
	foreach $campo (@campi_popup) {
		print TR(riga_popup($campo));
	}
	

	print "</table>\n";

	print p;

	print center(submit(-value=>'Registra'),
	              reset(-value=>'Ricomincia'));	
	print endform;

}


#scrive una riga della tabella che corrisponde ad un campo text
sub riga_text{

	$nome_campo = shift;

	return (td($left,   strong($nome_campo)), 
		td($right,  textfield(-name=>$nome_campo, -size=>'20'))
	);
}

#scrive una riga della tabella che corrisponde ad un campo popup
sub riga_popup{

	$car     = shift;
	$nome    = $$car[0];
	$valori  = $$car[1];
	$default = $$car[2];

	return( td($left, strong($nome)), 
		td($right, popup_menu(-name=>   $nome,
			      	      -values=> $valori,
			              -default=>$default))
      );

}

sub registra{


	tie (%voti, 'SDBM_File', 'voti', O_RDWR|O_CREAT, 0640);

	
	$chiave = '';
	foreach $variabile (@campi_chiave){
		if ($chiave eq ''){
			$chiave = param($variabile);
		} else {
			$chiave = $chiave . "#" . param($variabile);
		}
	}

	$valore = '';
	foreach $variabile (@campi_valore){
		if ($valore eq ''){
			$valore = param($variabile);
		} else {
			$valore = $valore . "#" . param($variabile);
		}
	}

	if ($voti{"$chiave"} eq ''){
		$voti{"$chiave"} = $valore;
	} else {
		$voti{"$chiave"} = $voti{"$chiave"} . "%" . $valore;
	}

	untie %voti;
	
	stampa_valori($chiave);

}


#riceve una chiave e stampa i campi associati alla chiave
sub stampa_valori{

	$chiave = shift;


	tie (%voti, 'SDBM_File', 'voti', O_RDONLY, 0640);
	$valore = $voti{$chiave};

	if ($voti{$chiave} eq ''){
		untie %voti; 
		&genera_form;
		exit;
	}

	@esami = split("%", $valore);

	foreach $esame (@esami){
		@valori = split("#", $esame);
		foreach $variabile (@campi_valore){
			$$variabile = shift(@valori);
		}

		@chiave = split('#', $chiave);
		foreach $variabile (@campi_chiave){
			$$variabile = shift(@chiave);
		}
	
	
		print table(
		    {-border	       =>'0', 
		     -align	       =>'center',
		     -cellpadding      =>'4',
		     -cellspacing      =>'3',
		     -width            =>'50%'}	); 

		foreach $variabile (@campi_chiave,@campi_valore){
	  		print TR(td($right, strong($variabile)),  
		   	td($left, strong($$variabile)));
		};


		print "</table>";
	}

	print startform(-method=>'GET', 
			-name=> 'registra' );

	print p;

	print center(submit(-value=>'Ricomincia'));	
	print endform;
}

