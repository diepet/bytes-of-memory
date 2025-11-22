#!/usr/bin/perl

use CGI ':all';
#use CGI::Pretty;
use SDBM_File;
use Fcntl;


$method = 'GET';
$url = 'http://www.studenti.diareti.diaedu.unisa.it/studenti/2002/diepet/magazzino.cgi';
$url_sign_in = 'http://www.studenti.diareti.diaedu.unisa.it/studenti/2002/diepet/sign-in.cgi';
$file_users = 'magazzino-users.dat';

$username = (CheckUsername(param('username')) || 
	     CheckUsername(cookie('username')));

$cookie = cookie(-name => 'username',
		 -value => $username,
		 -expires => '+3d');

print header(-cookie => $cookie);

print start_html(-title=>'Magazzino',
                 -bgcolor=>'white',
		 );

PrintTop();
if (not param()) {
    InitForm();
} else {
    $file_archive = 'magazzino.dat';
    $separator = ':';
    $user_separator = '#';

    @attrondisk = ('code', 'product', 'price', 'available');
    $primary_key = 'code';
    @other_attr = ('product', 'price', 'available');   

    @attronout = ('code', 'product', 'price', 'available');
    %printattr = (
		  'code' => 'Codice',
		  'product' => 'Prodotto',
		  'price' => 'Prezzo',
		  'available' => 'Disponibilità'
		  );
   
    %function = (
		 'Entra' => 'ChooseBuyProc',
		 'Registrati!' => 'SignInForm',
		 'Acquista' => 'BuyProc',
		 );
    
    $func_name = $function{ param('buy') || param('sign_in') || 
			    param('numprod')};
    
    ErrorForm() unless $func_name;

    &$func_name;

    PrintTile();

    untie %primary_key;
}



#############################################################################
sub InitForm {
    print startform({-method => $method, 
	       -action => $url});

    print center(h3("Ciao $username!"));

    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(td({-colspan => '2', -align => 'center'}, 
		      font({-color => 'black'}, strong('Autenticati!')))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Username')), 
		   td(textfield(-name => 'username', -size => '12', 
				-maxlength => '12', -default => "$username"))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Password')), 
		   td(password_field(-name => 'password', -size => '12', 
				-maxlength => '12'))),
		TR(td({-colspan => '2', -align => 'right'}, 
		      reset(-value => 'Reset'))),
		);
    
    print br;
    print center(submit(-name => 'buy',
			-value=>'Entra'),
		 );

    print br, br;
    print center(submit(-name => 'sign_in',
                        -value=>'Registrati!'),
                 );

    print endform;
}

sub SignInForm {
    print startform({-method => $method, 
		     -action => $url_sign_in});
    
    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(td({-colspan => '2', -align => 'center'}, 
		      font({-color => 'black'}, 
			   strong('Inserisci i tuoi dati')))),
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
		 -default => 'Magazzino');
    print hidden(-name => 'usersfile',
		 -default => $file_users);
    print hidden(-name => 'separator',
		 -default => $user_separator);
    print hidden(-name => 'source',
		 -default => $url);
    print hidden(-name => 'init_value',
		 -default => 0);

    print br;
    print center(submit(-name => 'sign-in',
			-value=>'Invia dati'),
		 );

    print endform;
}

sub ChooseBuyProc {

    PasswordCorrect() or return;

    print startform({-method => $method, 
		     -action => $url});

    print center(h3('Elenco prodotti'));

    PrintTable();

    print br, br;

    print table({-bgcolor => 'grey', -align => 'center',
		 -border => '0' },
		TR(td({-colspan => '2', -align => 'center'}, 
		      font({-color => 'black'}, 
			   strong('Scegli cosa comprare!')))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Codice')), 
		   td(textfield(-name => 'code', -size => '12'))),
		TR(td({ -bgcolor => 'grey', -align => 'right' }, 
		      font({-color => 'black'}, 'Quantità')), 
		   td(textfield(-name => 'numprod', -size => '12'))),
		TR(td({-colspan => '2', -align => 'right'}, 
		      reset(-value => 'Reset'))),
		);

    print br;
    print center(submit(-name => 'buy', -value => 'Acquista'));
    
    print endform;
}

sub BuyProc {

    open(F_ARCH, $file_archive) or return;
    
    print br;
    while(my $curr_tuple = <F_ARCH>) {
	chomp $curr_tuple;
	my @curr_tuple = split($separator, $curr_tuple);
	$curr_code = @curr_tuple[0];
	if($curr_code eq param('code')) {
	    close(F_ARCH);
	    $curr_available = @curr_tuple[-1];
	    if($curr_available > param('numprod')) {
		_UpdateFile($curr_code, $curr_available - param('numprod'));
		print center('Acquisto effettuato!'), br;
	    } else {
		print center('Disponibilità insufficiente alla richiesta'), br;
	    }
	    return;
	}
    }
    print center('Prodotto inesistente');
    close(F_ARCH);
    return;
}

sub ErrorForm {
    print center('Passaggio dei parametri errato!!');
}

sub PrintTop {
    print h1({-align => 'center'}, 'Magazzino');
    print hr, br, br;
}

sub PrintTile {
    print br,
    center(
	   a({-href => $url},
	     'Ritorna')
	   );
}

sub PrintTable {
    print '<table align="center" border=\'1\'>';

    _PrintFirstRow();
    _PrintRows();

    print '</table>';
}

sub _PrintFirstRow {
    print '<tr>';
    map { 
	print '<td align="left">';
	print strong($printattr{$_});
	print '</td>';
    } @attronout;
    print "</tr>\n";
}

sub _PrintRows {

    open(F_ARCH, $file_archive) or return;
    
    while($curr_tuple = <F_ARCH>) {
	chomp;

	my @curr_tuple = split($separator, $curr_tuple);
	map { $$_ = shift @curr_tuple; } @attrondisk;
	
	print '<tr>';
	map { print '<td align = "left">', $$_, '</td>'; } @attronout;
	print "</tr>\n";
    }

    close(F_ARCH);
}

sub PasswordCorrect {
    my $pwd_received = param('password');;

    tie (my %users, 'SDBM_File', $file_users, O_CREAT | O_RDWR, 0666);
    
    print br;
    foreach my $curr_user (keys %users) {
	my @curr_userinfo = split($user_separator, $users{$curr_user});
	if($curr_user eq param('username')) {
	    my $curr_password = @curr_userinfo[0];
	    if($curr_password eq param('password')) {
		my $lastname = @curr_userinfo[1];
		my $name = @curr_userinfo[2];
		my $access = ++@curr_userinfo[-1];
		my $new_userinfo = join($user_separator, @curr_userinfo);
		$users{$curr_user} = $new_userinfo;
		print center("Benvenuto $lastname $name!"), br;
		print center("Accessi effettuati $access");
		untie %users;
		return 1;
	    } else {
		print center('Password errata!');
		untie %users;
		return 0;
	    }	
	}
    }
    print center('Utente inesistente!');
    untie %users;
    return 0;
}

sub _UpdateFile {
    my $code_to_modify = $_[0];
    my $new_available = $_[1];

    open(F_ARCH, $file_archive) or die;
    open(F_TMP, ">tmp") or die;
    
    while(my $tuple = <F_ARCH>) {
	chomp $tuple;
	@tuple = split($separator, $tuple);
	if($tuple[0] eq $code_to_modify) {
	    @tuple[-1] = $new_available;
	}
	$tuple = join($separator, @tuple);
	print F_TMP "$tuple\n";
    }
    close F_TMP;
    close F_ARCH;

    open(FR, "tmp") or die;
    open(FW, ">$file_archive") or die;
    print FW while(<FR>);
    close(FR);
    close(FW);
    unlink("tmp");
}

sub CheckUsername {
    tie (my %users, 'SDBM_File', $file_users, O_RDONLY, 0666);
    if($users{$_[0]}) {
	untie %users; 
	return $_[0];
    } else {
	untie %users; 
	return '';
    }
}







