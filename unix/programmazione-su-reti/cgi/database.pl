#!/usr/bin/perl

use CGI ':all';
use CGI::Pretty;
use SDBM_File;
use Fcntl;

print header();
print start_html(-title=>'DATABASE',-bgcolor=>'white');
print h1({-align=>CENTER},'Database Squadra Di Calcio');
print p;

&Menu unless param();

if($val=param('Servizi')){
    &$val;
}

print end_html;

sub Menu{
#    print '<img src="../public_html/penguin.gif">';
#    print '<img src="http://karma.ced.net/~diepet/penguin.gif">';
    print center('<img src="http://karma.ced.net/~diepet/penguin.gif">');

    print hidden(-name=>'Servizi',''),

    startform(-method=>'GET',-name=>'registra'),
		   
    center(h1('Servizi Offerti')),
   
    center(radio_group(-name=>'Servizi',
		       -values=>['Aggiungi','Ricerca','Rimuovi'],
		       -default=>[''])),
    
    center(h2('Tipo Di Ricerca')),
    
    center(radio_group(-name=>'Cerca',
		       -values=>['Cognome','Nome','Ruolo','Salario'],
		       -default=>[''])),
		 
    h1(center(submit(-value=>'Entra')));
     
 #   hidden(-name=>'Servizi'),
    
    endform;
    
 
}
sub Rimuovi{
    @campi=('Servizi','Cerca');
    foreach $var(@campi){
	$$var=param($var);
    }
    print hidden(-name=>'Servizi','');
    print startform();
    print center(h1('Rimuovi Calciatore'));
    print table({-border=>'1',
		 -align=>'center',
		 -cellpadding=>'3',
		 -cellspacing=>'1',
		 -width=>'40%'},
		
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Cognome'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      textfield(-name=>'cognome',
				-size=>'20'))),
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Nome'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      textfield(-name=>'nome',
				-size=>'20'))),
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Ruolo'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		       popup_menu(-name=>'ruolo',
				       -values=>['Portiere','Difensore',
						'Centrocampista','Attaccante']
				  ),
		      )));

    print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
		    submit(-name=>'Servizi',-value=>'Elimina')));
    print h1(center(reset(-value=>'Pulisci')));
   
    print hidden(-name=>'Servizi');
    print endform;


}
sub Elimina{
    @campi=('cognome','nome','ruolo');
    foreach $var(@campi){
	$$var=param($var);
    }
    print startform();
    $entry=1;
    
    tie(%dati,'SDBM_File','Dati',O_RDWR, 0666);
    print center(h1("Calciatori Eliminati Dal Databese"));
    foreach $val(keys %dati){
	($cog,$nom)=split("#",$val);
	($ruo,$sal)=split("#",$dati{$val});
	if($cog eq $cognome && $nom eq $nome && $ruo eq $ruolo){
	    print center(h1("$cog $nom   Ruolo=$ruo   Salario=$sal"));
	    delete($dati{$val});
	    $entry=2;
	}
    }
    untie %dati;

    print center(h1('Nessuna Corrispondenza'))
	if($entry==1);

    print h1(center(submit(-name=>'Servizi',-value=>'Menu')));
    print endform;
}
sub Aggiungi {
    
    @campi=('Servizi','Cerca');
    foreach $var(@campi){
	$$var=param($var);
    }
    print hidden(-name=>'Servizi','');
    print startform();
    print center(h1('Aggiungi Calciatore'));
    print table({-border=>'1',
		 -align=>'center',
		 -cellpadding=>'3',
		 -cellspacing=>'1',
		 -width=>'40%'},
		
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Cognome'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      textfield(-name=>'cognome',
				-size=>'20'))),
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Nome'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      textfield(-name=>'nome',
				-size=>'20'))),
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Ruolo'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		       popup_menu(-name=>'ruolo',
				       -values=>['Portiere','Difensore',
						'Centrocampista','Attaccante']
				  ),
		      )),
		TR(td({-width=>'30%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      h1(strong('Salario'))),
		   td({-width=>'70%',
		       -bgcolor=>'#c2c2c2',
		       -align=>'center'},
		      textfield(-name=>'salario',
				-size=>'20'))));
		

    print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
		    submit(-name=>'Servizi',-value=>'Registra')));
    print h1(center(reset(-value=>'Pulisci')));
   
    print hidden(-name=>'Servizi');
    print endform;

}
sub Registra{
    print startform();
    @campi=('cognome','nome','ruolo','salario');
    foreach $var(@campi){
	$$var=param($var);
    }
 
    ###########################################
    #Utilizzo Di Hash Per Gestire Il File Dati#
    ###########################################
    tie(%dati,'SDBM_File','Dati',O_RDWR | O_CREAT, 0666);
    $primo=join'#',$cognome,$nome;
    $secondo=join'#',$ruolo,$salario;
    $dati{$primo}=$secondo;
    untie %dati;
    
    print center(h1('Registrazione Effettuata Con Successo'));
    print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
		    submit(-name=>'Servizi',-value=>'Aggiungi')));
   
    print hidden(-name=>'Servizi');
    print endform;
}


sub Ricerca{
    
    @campi=('Servizi','Cerca');
    foreach $var(@campi){
	$$var=param($var);
    }
    print hidden(-name=>'Servizi','');
    print startform();
    if($Cerca eq "Cognome"){
	print table({-border=>'1',
		     -align=>'center',
		     -cellpadding=>'3',
		     -cellspacing=>'1',
		     -width=>'40%'},
		    
		    TR(td({-width=>'30%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  h1(strong('Cognome'))),
		       td({-width=>'70%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  textfield(-name=>'cognome',
				    -size=>'20'))));
	
	print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
			submit(-name=>'Servizi',-value=>'Cerca_Cognome')));
    }
    if($Cerca eq "Nome"){
	print table({-border=>'1',
		     -align=>'center',
		     -cellpadding=>'3',
		     -cellspacing=>'1',
		     -width=>'40%'},
		    
		    TR(td({-width=>'30%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  h1(strong('Nome'))),
		       td({-width=>'70%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  textfield(-name=>'nome',
				    -size=>'20'))));
	
	    print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
		    submit(-name=>'Servizi',-value=>'Cerca_Nome')));
    }
    if($Cerca eq "Ruolo"){
	print table({-border=>'1',
		     -align=>'center',
		     -cellpadding=>'3',
		     -cellspacing=>'1',
		     -width=>'40%'},
		    
		    TR(td({-width=>'30%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  h1(strong('Ruolo'))),
		       td({-width=>'70%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  popup_menu(-name=>'ruolo',
				     -values=>['Portiere','Difensore',
					       'Centrocampista','Attaccante']
				     ))));	
	print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
			submit(-name=>'Servizi',-value=>'Cerca_Ruolo')));
    }
    if($Cerca eq "Salario"){
	print table({-border=>'1',
		     -align=>'center',
		     -cellpadding=>'3',
		     -cellspacing=>'1',
		     -width=>'40%'},
		    
		    TR(td({-width=>'30%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  h1(strong('Salario'))),
		       td({-width=>'70%',
			   -bgcolor=>'#c2c2c2',
			   -align=>'center'},
			  textfield(-name=>'salario',
				    -size=>'20'))));
	
	print h1(center(submit(-name=>'Servizi',-value=>'Menu'),
			submit(-name=>'Servizi',-value=>'Cerca_Salario')));
    }

    print hidden(-name=>'Servizi');
    print endform;    
    
        
}
sub Cerca_Cognome{
    print startform();
    $var=param('cognome');
    open(file,"<database.txt");
    print center(h1("Elenco Calciatori Con Cognome = $var"));
    $entry=1;
    tie(%dati,'SDBM_File','Dati',O_RDONLY, 0666);
    foreach $val(keys %dati){
	($cognome,$nome)=split("#",$val);
	($ruolo,$salario)=split("#",$dati{$val});
	if($cognome eq $var){
	    print center(h1("$cognome $nome   Ruolo=$ruolo   Salario=$salario"));
	    $entry=2;
	}
    }
    untie %dati;
    print center(h1('Nessuna Corrispondenza'))
	if($entry==1);

    endform();
}
sub Cerca_Nome{
    print startform();
    $var=param('nome');
    open(file,"<database.txt");
    print center(h1("Elenco Calciatori Con Nome = $var"));
    $entry=1;
    tie(%dati,'SDBM_File','Dati',O_RDONLY, 0666);
    foreach $val(keys %dati){
	($cognome,$nome)=split("#",$val);
	($ruolo,$salario)=split("#",$dati{$val});
	if($nome eq $var){
	    print center(h1("$cognome $nome   Ruolo=$ruolo   Salario=$salario"));
	    $entry=2;
	}
    }
    untie %dati;

    print center(h1('Nessuna Corrispondenza'))
	if($entry==1);
}
sub Cerca_Ruolo{
    print startform();
    $var=param('ruolo');
    open(file,"<database.txt");
    print center(h1("Elenco Calciatori Con Ruolo = $var"));
    $entry=1;
  tie(%dati,'SDBM_File','Dati',O_RDONLY, 0666);
    foreach $val(keys %dati){
	($cognome,$nome)=split("#",$val);
	($ruolo,$salario)=split("#",$dati{$val});
	if($ruolo eq $var){
	    print center(h1("$cognome $nome   Ruolo=$ruolo   Salario=$salario"));
	    $entry=2;
	}
    }
    untie %dati;

    endform();
}
sub Cerca_Salario{
    print startform();
    $var=param('salario');
    open(file,"<database.txt");
    print center(h1("Elenco Calciatori Con Salario Maggiore/Uguale Di $var"));
    $entry=1;
    
    tie(%dati,'SDBM_File','Dati',O_RDONLY, 0666);
    foreach $val(keys %dati){
	($cognome,$nome)=split("#",$val);
	($ruolo,$salario)=split("#",$dati{$val});
	if($salario>=$var){
	    print center(h1("$cognome $nome   Ruolo=$ruolo   Salario=$salario"));
	    $entry=2;
	}
    }
    untie %dati;
    if($entry==1){
	print center(h1("Nessuna Corrispondenza Trovata"));
    }
    endform();
    print h1(center(submit(-name=>'Servizi',-value=>'Torna Al Menu'),
		    submit(-name=>'Servizi',-value=>'Ricerca')));
    print hidden(-name=>'Servizi1');
}






