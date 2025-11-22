#!/usr/bin/perl

use CGI ':all';
#use CGI::Pretty;

%function = {

};

print header;

print start_html(-title=>'Esempio CGI',
                 -bgcolor=>'white'
		 );

if (not param()) {
    InitForm();
} else {
    if(param('manda_stringa')) {
	Echo(param('scrivi'));
    } else {
	Echo(param('scegli'));
    }
}



sub InitForm {
    print h1({-align => 'center'}, 'Et voilà!!');
    print font({-color => 'blue'}, 
	       p({-align => 'center'}, 
		 "azzo questo", br, "è un paragrafo!!"
		 ));
    print h1({-align => 'center'}, 'Et voilà!!');

    print table({-bgcolor => 'white', -align => 'center',
		 -border => '3' },
		TR(td({-colspan => '3', -align => 'center'}, 'azz')),
		TR(td('azz'), td('ulo'), td('ica')),
		TR(td('azz'), td('ulo'), td('ica')),
		);

    print br,
          center(
		 a({-href => 'http://karma.ced.net/~diepet/'}, 
		   'Diepet Home Page!!!')
		 );

    print br,
          center(img({-src => 'http://karma.ced.net/~diepet/penguin.gif'}));

    print startform({-method => 'GET', 
	       -action => 'http://karma.ced.net/diepet-cgi/primo_cgi.pl'});
    
    print table({-bgcolor => 'grey', -align => 'center',
		      -border => '0' },
		     TR(td({-colspan => '2', -align => 'center'}, 
			   strong('Il mio form!'))),
		     TR(td({ -bgcolor => 'grey', -align => 'right' }, 
			   font({-color => 'white'}, 'Scrivi')), 
			td(textfield(-name => 'scrivi', -size => '50'))));

    print br;
    %labels = (
	       'azz' => 'o s',
	       'ulo' => 'o m',
	       'ica' => 'a p',
	       );
    print table({-bgcolor => 'grey', -align => 'center',
		      -border => '0' },
		     TR(td({-colspan => '2', -align => 'center'}, 
			   strong('Pop-Up Menu... Wow!!'))),
		     TR(td({ -bgcolor => 'grey', -align => 'right' }, 
			   font({-color => 'white'}, 'Scegli')), 
			td(popup_menu('scegli',['azz', 'ulo', 'ica'],
				      'fica', \%labels))));


    print br;
    print center(submit(-name => 'manda_stringa',
			-value=>'Manda Stringa'),
		 submit(-name => 'manda_popup',
			-value=> 'Manda Popup'),
		 reset(-value=>'Reset'));          
    
    print endform;
		 	   
}

sub Echo {

    print h1({-align => 'center'}, shift @_);

#    print startform({-method => 'GET', 
#	       -action => 'http://karma.ced.net/diepet-cgi/primo_cgi.pl'});
#    print center(submit(-value=>'Ritorna'));    
#    print endform;

    print br,
          center(
		 a({-href => 'http://karma.ced.net/diepet-cgi/primo_cgi.pl'}, 
		   'Ritorna')
		 );


}
