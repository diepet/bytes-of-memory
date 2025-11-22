#!/usr/bin/perl
#esempio per Manipolare Hash

%anno = (
 'Antonio'      => 'primo',
 'Carlo'        => 'secondo',
 'Luigi'        => 'primo',
 'Franco'       => 'terzo',
);
 
print "Carlo e\' iscritto al $anno{'Carlo'} anno\n";

$anno{'Luca'}  = 'secondo';
$anno{'Lucio'} = $anno{'Luigi'};

print"Scorriamo la tavola hash\n";
foreach $studente (keys %anno){
	print "$studente\te\` iscritto al $anno{$studente} anno\n";
}

print"\nCancelliamo Carlo\n";
delete($anno{'Carlo'});

print"Scorriamo la tavola hash in ordine alfabetico\n";

foreach $studente (sort keys %anno){
	print "$studente\te\` iscritto al $anno{$studente} anno\n";
}

