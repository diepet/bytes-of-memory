#!/usr/bin/perl
#script gestione0.pl   versione base

use CGI ':all';
use CGI::Pretty;


$voti_array = ['18', '19', '20', '21', '22', '23', '24', '25', '26', '27', '28', '29', '30'];


print header;

print start_html(-title=>'Registrazione esami',
		 -bgcolor=>'white');

print h1('Registrazione esami');
print p;

&genera_form unless param();
&registra    unless !param();


print end_html;

sub genera_form
{
	print startform(-method=>'GET', 
			-name=> 'registra' );

	print table({-border	       =>'0', 
		     -align	       =>'center',
		     -cellpadding      =>'4',
		     -cellspacing      =>'3',
		     -width            =>'50%'}, 

		TR(linea('Nome')),
		TR(linea('Cognome')),
		TR(linea('Matricola')),
		TR(linea('Esame')),
		TR( td({-width    => '30%', 
		        -bgcolor  => '#c2c2c2',
		        -align    => 'right'},
		         strong('Voto')), 
		     td({-width    => '30%', 
		        -bgcolor  => '#c2c2c2',
		        -align    => 'center'},
			 popup_menu(-name=>'Voto',
				    -values=>$voti_array,
				    -default=>'18')))
								);

	print p;

	print center(submit(-value=>'Registra'),
	              reset(-value=>'Ricomincia'));	
	print endform;

}


sub linea{

$nome_campo = shift;

return (td({-width    => '30%', 
		    -bgcolor  => '#c2c2c2',
		    -align    => 'right'},
		    strong($nome_campo)), 
			td({-width    => '70%', 
			    -bgcolor  => '#c2c2c2',
			    -align    => 'left'},
			    textfield(-name=>$nome_campo, 
				      -size=>'20')));
}


sub registra{



	@campi = ('Nome' , 'Cognome', 'Matricola', 'Esame', 'Voto');
	foreach $variabile (@campi){
		$$variabile  = param($variabile);
	}

	open (VOTI, ">>voti.txt");
	print VOTI "$nome $cognome $matricola $esame $voto\n";
	close (VOTI);


	$right= {-width    => '30%', 
	    -bgcolor  => '#c2c2c2',
	    -align    => 'right'};

	$left= {-width    => '70%', 
	    -bgcolor  => '#c2c2c2',
	    -align    => 'left'};

	print table(
		    {-border	       =>'0', 
		     -align	       =>'center',
		     -cellpadding      =>'4',
		     -cellspacing      =>'3',
		     -width            =>'50%'}	, 

	  TR(td($right, strong('Nome')),      td($left, strong($nome))),
	  TR(td($right, strong('Cognome')),   td($left, strong($cognome))),
	  TR(td($right, strong('Matricola')), td($left, strong($matricola))),
	  TR(td($right, strong('Esame')),     td($left, strong($esame))),
	  TR(td($right, strong('Voto')),      td($left, strong($voto))),
	);

	print startform(-method=>'GET', 
			-name=> 'registra' );

	print p;

	print center(submit(-value=>'Registra'),
	             reset(-value=>'Ricomincia'));	
	print endform;
}

