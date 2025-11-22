#!/usr/bin/perl

#script gestione2.pl versione deluxe con cookies
use CGI ':all';
use CGI::Pretty;

$colore = param('Colore') || cookie('Colore') || 'white';
$cookie = cookie(
		-name  => 'Colore',
		-value => $colore,
	        -expires => '+3d');


$voti_array   = ['18', '19', '20', '21', '22', '23', '24', '25', '26', '27', '28', '29', '30'];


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
# il come del campo 
# un puntatore ad array dei valori
# il valore di default
$colori_array = ['white', 'yellow', 'green', 'lightblue'];
@campi_popup = (['Voto', $voti_array, '18'], ['Colore', $colori_array, 'white']);

print header(-cookie=>$cookie);

print start_html(-title=>'Registrazione esami',
		 -bgcolor=>$colore);


print h1('Registrazione esami');
print p;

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



	open (VOTI, ">>voti.txt");

	foreach $variabile (@campi_text, @campi_popup){
		print VOTI param($variabile), " ";
	}
	print VOTI "\n";
	close (VOTI);


	print table(
		    {-border	       =>'0', 
		     -align	       =>'center',
		     -cellpadding      =>'4',
		     -cellspacing      =>'3',
		     -width            =>'50%'}	); 

	foreach $variabile (@campi_text){
	  print TR(td($right, strong($variabile)),  
		   td($left, strong(param($variabile))));
	};

	foreach $variabile (@campi_popup){
	  $nome_campo = $$variabile[0];
	  print TR(td($right, strong($nome_campo)),  
		   td($left, strong(param($nome_campo))));
	};

	print "</table>";
	print startform(-method=>'GET', 
			-name=> 'registra' );

	print p;

	print center(submit(-value=>'Ricomincia'));	
	print endform;
}

