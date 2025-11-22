#!/usr/bin/perl

print "Content-type: text/html\n\n";

$arg = $ENV{"QUERY_STRING"};

#leggi gli argomenti
@var = split(/&/, $arg);	#spacca la stringa alle &
				#ottieni coppie nome=valore

foreach $var (@var){		#per ogni coppia nome=valore
				#spezza in corr. delle =
	($nome_var,$val_var) = split(/=/,$var);
	$$nome_var = $val_var;
}

open (VOTI, ">>voti.txt");
print VOTI "$nome $cognome $matricola $esame $voto\n";
close VOTI;

print <<MESSAGGIO

<html>
<head> <title>Prenotazione per Prog. su Reti</title></head>
<body bgcolor="white">
<h1>Registrazione esame effettuata</h1>
<p>

<center>
<table border="0" cellpadding="4" cellspacing="3" width="50%">

<tr>
	<td width="30%" bgcolor="#c2c2c2" align=right> 
		<strong>Cognome</strong> </td>
	<td width="70%" bgcolor="#c2c2c2" align=left> 
		$cognome
</tr>

<tr>
	<td width="30%" bgcolor="#c2c2c2" align=right> 
		<strong>Nome</strong> </td>
	<td width="70%" bgcolor="#c2c2c2" align=left> 
		$nome
</tr>

<tr>
	<td width="30%" bgcolor="#c2c2c2" align=right> 
		<strong>Matricola <br></strong> </td>
	<td width="70%" bgcolor="#c2c2c2" align=left> 
		$matricola
</tr>

<tr>
	<td width="30%" bgcolor="#c2c2c2" align=right> 
		<strong>Esame <br></strong> </td>
	<td width="70%" bgcolor="#c2c2c2" align=left> 
		$esame
</tr>

<tr>
	<td width="30%" bgcolor="#c2c2c2" align=right> 
		<strong>Voto <br></strong> </td>
	<td width="70%" bgcolor="#c2c2c2" align=left> 
		$voto
</tr>

</table>

<hr>
MESSAGGIO


