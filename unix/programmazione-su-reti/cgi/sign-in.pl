#!/usr/bin/perl

use CGI ':all';
#use CGI::Pretty;
use SDBM_File;
use Fcntl;

#parametri da leggere: usersfile, title, source, init_value(opzionale)

@userattr = ('user_passwd', 'lastname', 'name', 'city', 'email');
$separator = param('separator');

print header;

print start_html(-title=>'Sign In',
                 -bgcolor=>'white'
		 );
PrintTop();

tie(%info, 'SDBM_File', param('usersfile'), O_CREAT | O_RDWR, 0666);

$output = CheckParam() || CheckUser() || SaveNewUser();
print $output;

PrintTile();

untie %info;


sub PrintTop {
    print h1({-align => 'center'}, param('title'));
    print hr, br, br;
}

sub PrintTile {
    print br,
    center(
	   a({-href => param('source')},
	     'Back')
	   );
}

sub CheckParam() {
    my $result = '';

    foreach my $attr ('username', @userattr) {
	if(not param($attr)) {
	    $result .= "Miss $attr attribute".br;
	}
    }

    $result = center(h1('Sign-In Error!'), $result)
	if($result);

    return $result;
}

sub CheckUser() {
    if($info{param('username')}) {
	return center(h1('Sign-In Error!').'User '.param('username').' already present');
    } else {
	return '';
    }
}

sub SaveNewUser {
    my $new_user_info = '';

    map { $new_user_info .= param($_).$separator;  } @userattr;
    $new_user_info .= param('init_value');

    $info{param('username')} = $new_user_info;

    return center(h1('Registration complete!'));
}
