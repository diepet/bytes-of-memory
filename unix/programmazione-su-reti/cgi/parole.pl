#!/usr/bin/perl

# Esame 28 giugno

use CGI ':all';
use CGI::Pretty;
use SDBM_File;
use Fcntl;

$colors = [qw(red  blue  green  white  lightblue  yellow)];
%col_labels = (
	       'red' => 'Rosso',
	       'blue' => 'Blue',
	       'green' => 'Verde',
	       'white' => 'Bianco',
	       'lightblue' => 'Azzurro',
	       'yellow' => 'Giallo',
	       );

$bgcolor = param('bgcolor') || cookie('bgcolor') || 'white';
$cookie = cookie(-name => 'bgcolor',
		 -value => $bgcolor,
		 -expires => '+3d');

$method = 'GET';
$url = 'http://karma.ced.net/diepet-cgi/parole.pl';
#$url = 'http://www.studenti.diareti.diaedu.unisa.it/studenti/2002/diepet/parole.cgi';

$center = {-align => 'center' };

print header(-cookie => $cookie);

print start_html(-title=>'Prova esame 28 giugno',
                 -bgcolor=>$bgcolor,
		 );

PrintTop();
if (not param()) {
    InitForm();
} else {
    $file_archive = 'parole';

    %function = (
		 'Inserisci' => 'InsertProc',
		 'Cerca' => 'SearchProc',
		 'Cancella' => 'RemoveProc',
		 'Dump' => 'DumpProc',		 
		 );
    
    $func_name = $function{ param('insert') || param('search') || 
			    param('remove') || param('dump') };
    ErrorMissFunc() unless $func_name;

    $parola = param('word');

    &$func_name;

    PrintTile();
}



#############################################################################
sub InitForm {
    print startform({-method => $method, 
	       -action => $url});

    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(
		   td({-colspan => '2', -align => 'center'}, 
		      strong('Inserisci parola'))
		   ),
		TR(
		   td({ -bgcolor => 'grey', -align => 'center' }, 
		      'Parola'), 
		   td(textfield(-name => 'word', -size => '20'))
		   ),
		TR(
		   td({-colspan => '2', -align => 'right'}, 
		      reset(-value => 'Reset'))
		   ),
		);
    
    print br;
    print center(submit(-name => 'insert',
			-value=>'Inserisci'),
		 submit(-name => 'search',
			-value=>'Cerca'),
		 submit(-name => 'remove',
			-value=>'Cancella'),
		 submit(-name => 'dump',
			-value=>'Dump'),		 
		 );

    print br, br;
    print center(scrolling_list(-name => 'bgcolor',
				-values => $colors,
				-default => $bgcolor,
				-size => 1,
				-labels => \%col_labels
				)
		 );

    print endform;
}


sub ErrorMissFunc {
    print center('Devi scegliere un operazione!');
    PrintTile();
    exit;
}

sub ErrorMissWord {
    print center('Devi scegliere una parola!');
    PrintTile();
    exit;
}

sub PrintTop {
    print h1({-align => 'center'}, 'Parole');
    print hr, br, br;
}

sub PrintTile {
    print br,
    center(
	   a({-href => $url},
	     'Ritorna')
	   );
}

sub InsertProc {
    print center(h3('Inserimento'));

    ErrorMissWord() unless $parola;

    tie(my %occorrenze, 'SDBM_File', $file_archive, O_CREAT | O_WRONLY, 0666);

    print center("Il numero di occorrenze di $parola è di ",
		 ++$occorrenze{$parola}), 
          br;

    untie %occorrenze;
}

sub SearchProc {
    my $result;

    print center(h3('Ricerca'));

    ErrorMissWord() unless $parola;

    tie(my %occorrenze, 'SDBM_File', $file_archive, O_RDONLY, 0666);   

    $result = $occorrenze{$parola} || 0;
    print center("Il numero di occorrenze di $parola è $result");

    print br;

    untie %occorrenze;
}

sub RemoveProc {
    my $result;

    print center(h3('Cancellazione'));

    ErrorMissWord() unless $parola;

    tie(my %occorrenze, 'SDBM_File', $file_archive, O_RDWR, 0666);

    if($occorrenze{$parola}) {
	$result = --$occorrenze{$parola};
	delete $occorrenze{$parola} if(not $result);
    } else {
	$result = -1;
    }
    
    print center("Il numero di occorrenze di $parola è $result");
    print br;

    untie %occorrenze;
}

sub DumpProc {
    print center(h3('Dump'));

    tie(my %occorrenze, 'SDBM_File', $file_archive, O_CREAT | O_RDONLY, 0666);

    print table({-border           =>'1',
		 -align            =>'center',
	     });
    
    print TR(
	     td($center, strong('Parola')),
	     td($center, strong('Occorrenze'))
	     );
    
    foreach my $parola (keys %occorrenze) {
	print TR(
		 td($center, $parola),
		 td($center, $occorrenze{$parola})
		 );
	
    }
    print "</table>\n";
    
    untie %occorrenze
}
