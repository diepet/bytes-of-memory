#!/usr/bin/perl

# copia di un file in 3 righe di codice
#open(FR, $ARGV[0]) or die "Input file $ARGV[0] inesistente\n";
#open(FW, ">$ARGV[1]") or die "Non hai inserito output file\n";
#print FW while(<FR>);

# modifica del sesto carattere in una stringa (tecnica poco efficiente)
#$x = "Cazzarola!\n";
#$temp = split('', $x);
#$temp[5] = 'Y';
#$x = join('', @temp);
#print $x;

# memorizzazione di riferimenti a lista in un hash
#@list = (3, 4, 5, 6);
#$hash{'key1'} = 5;
#$hash{'key2'} = \@list;
#$ptr = \@list;
#print $hash{'key1'}, "\n";
#print @list, "\n";
#print @$hash{'key2'}, "\n";
#print @$ptr, "\n";

# modifica del carattere di fine stringa
#$/ = '#';
#chomp($input = <STDIN>);
#print "$input \n";
#$/ = "\n";
#chomp($input = <STDIN>);
#print "$input \n";

# prova di un modulo
#use fstrings;
#use fstrings ':exp3';
#print count_char('cazzarola', 'a'), "\n";
#print "\$u: $u\n";
#print "\$i: $i\n";

# prova espressione regolare di data corretta
#print 'Inserisci data: ';
#chomp($data = <>);
#if($data =~ m/([1-31]//[1|3|5|7|8|10|12])|([1-30]//[4|6|9|11])|([1-28]//[2])/) {
#    if($data =~ /[1-31]\/[1|3|5|7|8|10|12]/) {
#	print "Data regolare\n";
#    } else {
#	print "Data non regolare\n";
#    }
#}

# prova espressione regolare
#$x = "Porca ZozZozza!";
#$x =~ s/z/x/gi;
#print "$x\n";

# prova operatore di upper case \U
#$x = 'pussy';
#print "\U$x\n";
#print "$x\n";

# apertura file dal file descriptor (dup)
#open(FW, "+>azz.txt") or die "Non hai inserito output file\n";
#$file_no = fileno(FW);
#open(NEW_FH, "+>&=$file_no");
#print "File Descriptors: ", fileno(FW), ' ', fileno(NEW_FH), "\n";
#print NEW_FH "prova\n";
#close NEW_FH;
#print FW "prova2\n";
#close FW;

# incremento di un valore hash non esistente (lo crea e lo pone a 1)
#%hash = {
#   'a' => 0,
#   'b' => 1,
#   'c' => 2,
#;
#%hash{'a'}++;
#%hash{'d'}++;
#print $hash{'a'}, " ", $hash{'d'}, "\n";

# differenza tra la delete e la splice su una lista
#@lista = ('a', 'b', 'c', 'd', 'e');
#delete($lista[2]);
#print "@lista\n";
#print scalar(@lista), "\n";
#@lista = ('a', 'b', 'c', 'd', 'e');
#splice(@lista, 2, 1);
#print "@lista\n";
#print scalar(@lista), "\n";

# espressioni regolari : operatore di matching
#$_ = "xxx YYY zzz\nfff eee\n";
#$_ = '345 987';
#@list = m/\d+/g;
#print "@list", "\n";

$str = 'rew@3trw';
print "ok\n" if $str =~ m/([a-z]|[A-Z])+@([a-z]|[A-Z])+/;;
