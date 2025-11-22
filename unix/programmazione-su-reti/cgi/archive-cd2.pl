#!/usr/bin/perl

use CGI ':all';
#use CGI::Pretty;
use SDBM_File;
use Fcntl;

$username = param('username') || cookie('username') || '';
$username = '' if(param('logout'));
$cookie_user = cookie(-name => 'username',
		      -value => $username,
		      -expires => '+3d');

$user_passwd = param('user_passwd') || cookie('username') || '';
$user_passwd = '' if(param('logout'));
$cookie_pwd = cookie(-name => 'user_passwd',
		     -value => $user_passwd,
		     -expires => '+3d');
@userattr = ('lastname', 'name', 'city', 'email', 'user_passwd');


print header(-cookie => [$cookie_user, $cookie_passwd]);

print start_html(-title=>'Archivio Compact Disc',
                 -bgcolor=>'white'
		 );

PrintTop();
if (not param()) {
    InitForm();
} else {
    $file_archive = 'CD.dat';
    $file_password = 'passwd.dat';
    $file_users = 'CD-users.dat';
    $separator = '##';
    $t_separator = '%%';
    $user_separator = '||';

    @attrondisk = ('artista', 'titolo', 'anno', 'casa');
    @primary_key = ('artista', 'titolo');
    @other_attr = ('anno', 'casa');    

    @attronout = ('artista', 'titolo', 'anno', 'casa');
    %printattr = (
		  'artista' => 'Artista',
		  'titolo' => 'Titolo',
		  'anno' => 'Anno',
		  'casa' => 'Casa Discografica'
		  );
   
    %function = (
		 'Aggiungi' => 'AddProc',
		 'Rimuovi' => 'RemoveProc',
		 'Cerca' => 'SearchProc',
		 'Visualizza lista completa' => 'ListProc',
		 'Rimuovi selezionati' => 'RemoveSelectedProc',
		 'Invia' => 'InitForm',
		 'Registrati!' => 'SignInForm',
		 );
    
    $func_name = $function{ param('add') || param('remove') ||
			    param('search') || param('list_all') ||
			    param('remove_selected') || param('sign_in')};
    
    ErrorForm() unless $func_name;

    tie(%primary_key, 'SDBM_File', $file_archive, O_CREAT | O_RDWR, 0666);

    &$func_name;

    PrintTile();

    untie %primary_key;
}


sub InitForm {
    print startform({-method => 'GET', 
	       -action => 'http://karma.ced.net/diepet-cgi/archive-cd.pl'});
    
    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(td({-colspan => '2', -align => 'center'}, 
		      font({-color => 'black'}, strong('Dati CD')))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Artista')), 
		   td(textfield(-name => 'artista', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Titolo')), 
		   td(textfield(-name => 'titolo', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Anno')), 
		   td(textfield(-name => 'anno', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Casa discografica')), 
		   td(textfield(-name => 'casa', -size => '50'))),
		TR(td({-colspan => '2', -align => 'right'}, 
		      reset(-value => 'Reset')))
		);
    
    print br;
    print center(submit(-name => 'search',
			-value=>'Cerca'),
		 );

    print br;
    print center(
		 submit(-name => 'add',
			-value=>'Aggiungi'),
		 submit(-name => 'remove',
			-value=> 'Rimuovi')
		 );
    
    print table({-align => 'center', -border => '0' },
		TR(td({-align => 'right'}, 'Password'),
		   td(password_field(-name => 'passwd',
				  -size => 8,
				  -maxlength => 8)))
		);

    print br, br;
    print center(submit(-name => 'list_all',
			-value=>'Visualizza lista completa'),
		 );

    if(not $username) {
	
	print br, br;
	print table({-bgcolor => 'grey', -align => 'center',
		     -border => '0' },
		    TR(td({-colspan => '2', -align => 'center'}, 
			  strong('Autenticazione'))),
		    TR(td({-bgcolor => 'grey', -align => 'right'}, 'Username'), 
		       td(textfield(-name => 'username', -size => 12, 
				    -maxlength => 12))),
		    TR(td({-bgcolor => 'grey', -align => 'right'}, 'Password'), 
		       td(password_field(-name => 'userpasswd', -size => 12,
					 -maxlength => 12))),
		    TR(td({-colspan => '2', -align => 'center'}, 
			  submit(-name => 'send_auth',
				 -value => 'Invia'))),
		    );			
    } else {
	print br, br;
	print center("Ciao $username!");
	print center(submit(-name => 'logout',
			    -value=>'Logout'),
		     );	
    }

    print br, br;
    print center(submit(-name => 'sign_in',
			-value=>'Registrati!'),
		 );
    
    print endform;
}

sub SignInForm {
    print startform({-method => 'GET', 
		     -action => 'http://karma.ced.net/diepet-cgi/sign-in.pl'});
    
    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(td({-colspan => '2', -align => 'center'}, 
		      font({-color => 'black'}, strong('Inserisci i tuoi dati')))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Cognome')), 
		   td(textfield(-name => 'lastname', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Nome')), 
		   td(textfield(-name => 'name', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Città')), 
		   td(textfield(-name => 'city', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'E-Mail')), 
		   td(textfield(-name => 'email', -size => '50'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Username')), 
		   td(textfield(-name => 'username', -size => '12',
				-maxlength => '12'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Password')), 
		   td(password_field(-name => 'user_passwd', -size => '12',
				     -maxlength => '12'))),
		TR(td({-colspan => '2', -align => 'right'}, 
		      reset(-value => 'Reset')))
		);
    
    print hidden(-name => 'title',
		 -default => 'Archivio CD');
    print hidden(-name => 'usersfile',
		 -default => $file_users);
    print hidden(-name => 'separator',
		 -default => $user_separator);
    print hidden(-name => 'source',
		 -default => 'http://karma.ced.net/diepet-cgi/archive-cd.pl');

    print br;
    print center(submit(-name => 'sign-in',
			-value=>'Invia dati'),
		 );

    print endform;
}

sub AddProc {
    if(not CheckPassword()) {
	print center(h3('Password incorrect'));
	return;
    }

    foreach my $attr (@primary_key, @other_attr) {
	if(not param($attr)) {
	    print center("Miss $printattr{$attr} attribute");
	    return;
	}
	$$attr = param($attr);
    }
    my @pk_value = map { $$_ } @primary_key;
    my $pk_value = join($separator, @pk_value);

    my $out_tuple;
    if($primary_key{$pk_value}) {
	print center(h1("Already present"));
	$out_tuple = $primary_key{$pk_value};
    } else {
	my @tuple = map { $$_ } @attrondisk;
	my $tuple = join($separator, @tuple);
	
	$primary_key{$pk_value} = $tuple;
	$out_tuple = $tuple;
	print center(h1("Add Complete"));
    }

    print br;

    PrintTable($out_tuple);
}

sub RemoveProc {
    if(not CheckPassword()) {
	print center(h3('Password incorrect'));
	return;
    }

    print startform({-method => 'GET', 
	       -action => 'http://karma.ced.net/diepet-cgi/archive-cd.pl'});

    SearchProc();

    print br;
    print center(submit(-name => 'remove_selected',
			-value=>'Rimuovi selezionati'),
		 );

    print endform;
}

sub RemoveSelectedProc {
    my @list_pk = param('list_keys');
    
    my $there_is_a_select = 0;
    foreach my $pk_values (@list_pk) {
	if(param($pk_values)) {
	    delete $primary_key{$pk_values};
	    $there_is_a_select = 1;
	}
    }

    if(not $there_is_a_select) {
	print br, center(h3('Nothing to remove!'));
    } else {
	print br, center(h3('Remove complete!')), br;
    }
}

sub SearchProc {
    my $is_pk = 1;
    my $key_of_search;
    my $key_of_search_values;
    my $old_input_separator;

    foreach my $attr (@primary_key) {
	if(not param($attr)) {
	    $is_pk = 0;
	} else {
	    $$attr = param($attr);
	    $key_of_search .= $attr.$separator;
	    $key_of_search_values .= $$attr.$separator;
	}
    }

    if($is_pk) {
	($old_input_separator, $/) = ($/, $separator);
	chomp($key_of_search_values);
	$/ = $old_input_separator;
	
	(print center(h3("Search terminated with no any result!")) and return)
	    unless $primary_key{$key_of_search_values};
	
	PrintTable($primary_key{$key_of_search_values});
	return;
    }

    foreach my $attr (@other_attr) {
	if(param($attr)) {
	    $$attr = param($attr);
	    $key_of_search .= $attr.$separator;
	    $key_of_search_values .= $$attr.$separator;
	}
    }

    ($old_input_separator, $/) = ($/, $separator);
    chomp($key_of_search_values);
    chomp($key_of_search);
    $/ = $old_input_separator;

    my %hash_new_key = MakeHashFromKey($key_of_search);

    if(not $hash_new_key{$key_of_search_values}) {
	print center(h3("Search terminated with no any result!"));	
    } else {
	PrintTable($hash_new_key{$key_of_search_values});    
    }
}

sub ListProc {
    my $list_tuple;
    foreach my $pk_values (keys %primary_key) {
	$curr_tuple = $primary_key{$pk_values};
	$list_tuple .= $curr_tuple.$t_separator;
    }
    PrintTable($list_tuple);
}

sub ErrorForm {
    print center('Passaggio dei parametri errato!!');
}

sub PrintTop {
    print h1({-align => 'center'}, 'Archivio CD');
    print hr, br, br;
}

sub PrintTile {
    print br,
    center(
	   a({-href => 'http://karma.ced.net/diepet-cgi/archive-cd.pl'},
	     'Ritorna')
	   );
}

sub PrintTable {
    print '<table align="center" border=\'1\'>';

    _PrintFirstRow();
    _PrintRows($_[0]);

    print '</table>';
}

sub _PrintFirstRow {
    print '<tr><td></td>';
    map { 
	print '<td align="left">';
	print strong($printattr{$_});
	print '</td>';
    } @attronout;
    print "</tr>\n";
}

sub _PrintRows {
    my @tuples = split($t_separator, @_[0]);
    my $n_rows = @tuples;
    
    my @pk_values = GetPrimaryKeysValues(@tuples);
    print hidden(-name => 'list_keys',
		 -default => \@pk_values);

    for(my $i = 0; $i<$n_rows; $i++) {
	@curr_tuple = split($separator, shift @tuples);
	map { $$_ = shift @curr_tuple; } @attrondisk;

	print '<tr>';
	print '<td align="center">';
	print checkbox(-name => shift @pk_values, -label => '');
	print '</td>';
	map { print '<td align = "left">', $$_, '</td>'; } @attronout;
	print "</tr>\n";
    }
}

sub GetPrimaryKeysValues {
    my @list_values_primary_key = ();

    foreach my $curr_tuple (@_) {
	@curr_tuple = split($separator, $curr_tuple);
	map { $$_ = shift @curr_tuple; } @attrondisk;

	my @values_primary_key = ();
	map { @values_primary_key = (@values_primary_key, $$_); } @primary_key;
	$values_primary_key = join($separator, @values_primary_key);
	@list_values_primary_key = (@list_values_primary_key, 
				    $values_primary_key);
    }
    return @list_values_primary_key;    
}

#Costruisce una tabella hash che ha il nome dell'insieme di attributi
#(separatati dal carattere separatore) passatagli come primo argomento.
#Le chiavi della tabella hash sono i valori (separati sempre dal carattere
#separatore) letti in ogni attributo sull'insieme di attributi passato.
#I valori della tabella hash sono uno o più tuple (separate dallo "\n").
sub MakeHashFromKey {
    my $key_attributes = $_[0];
    my $tuple;
    my %new_hash = ();
    my $old_input_separator;

    my @list_key_attr = split($separator, $key_attributes);
    foreach $tuple (values %primary_key) {
#	print "TUPLE: $tuple\n";
	my @tuple = split($separator, $tuple);
	map { $$_ = shift @tuple } @attrondisk;

	my $key = '';
	map { $key .= $key.$$_.$separator; } @list_key_attr;

	($old_input_separator, $/) = ($/, $separator);
	chomp($key);
	$/ = $old_input_separator;

	$new_hash{$key} = $new_hash{$key}.$tuple.$t_separator;
    }
    return %new_hash;
}

sub CheckPassword {
    open (F_PASSWD, "<$file_password") or
	(print "Error open $file_password\n" and return 0);
    chomp(my $passwd = <F_PASSWD>);
    close F_PASSWD;

    $password_received = param('passwd');
    return ($password_received eq $passwd);
}
