#!/usr/bin/perl
#a differenza dell'esempio precedente 
#il nome completo puo' essere costruito
#concatenando il nome del package e dell'identificatore

package Alpha;
$name = 'primo';

package Beta;
$name = 'secondo';

package Gamma;
$name = 'terzo';

@packages = qw(Alpha Beta Gamma);

foreach $package (@packages){
	$var = "$package".'::name';   #concateno nome del package e di id
	print '$name ',"ha valore $$var nel package $package\n";
}


