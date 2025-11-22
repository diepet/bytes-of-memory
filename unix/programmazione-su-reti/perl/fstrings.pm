package fstrings;
use     Exporter;

our @ISA       = qw(Exporter);
our @EXPORT    = qw(count_char);    # Symbols to be exported by default
our @EXPORT_OK = qw($exp);          # Symbols to be exported on request
our %EXPORT_TAGS = (
		    exp1 => ['$a', '$e'],
		    exp2 => ['$i', '$o'],
		    exp3 => ['$u', 'count_char'],
		    );
our $VERSION   = 1.00;              # Version number

Exporter::export_ok_tags(qw(exp1 exp2 exp3));


### Include your variables and functions here

$exp = 4;
$a = 'a';
$e = 'e';
$i = 'i';
$o = 'o';
$u = 'u';

sub count_char {
    my @str = split('', $_[0]);
    my $char = $_[1];
    my $count = 0;

    foreach $c (@str) {
	$count++ if($c eq $char);
    }

    return $count;
}


1;

