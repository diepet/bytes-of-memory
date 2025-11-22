#!/usr/bin/perl

print "Content-type: text/html\n\n";


open (VOTI, "<voti.txt");
while($linea=<VOTI>){
	chomp $linea;
	($nome,$cognome,undef,undef,$voto) = split(/ /,$linea);
	$chiave="$cognome#$nome";
	$voti{"$chiave"} .= "$voto ";
}
close VOTI;

$intesta_table  = '<center> ';
$intesta_table .= '<table border="0" cellpadding="4" cellspacing="3" ';
$intesta_table .= 'width="50%">';


print "<head><title>Medie</title></head>\n";
print "<body bgcolor='white'>\n";
print "<h1>Prospetto medie</h1><p>\n";
print "$intesta_table\n";

foreach $stud (sort keys %voti){

	$voti         = $voti{"$stud"};
	@voti         = split(" ",$voti);
	$numero_esami = 0;
	$totale	      = 0;

	foreach $esame (@voti){
		$totale       += $esame;
		$numero_esami += 1;
	}

	next unless ($numero_esami>0);
		
	($cognome,$nome) = split("#",$stud);
	$media		 = $totale/$numero_esami;

	print '<tr>';
	print '<td width=80% bgcolor="#c2c2c2" align=left><strong>';
	print "$nome $cognome";
	print '</strong></td>';
	print "\n";
	print '<td width=20% bgcolor="#c2c2c2" align=left><strong>';
	print "$media";
	print '</strong></td>';
	print "\n";
	print '</tr>';
	print "\n";
}
	
print '</table>';
print "\n";
print '</center>';
print "\n";
