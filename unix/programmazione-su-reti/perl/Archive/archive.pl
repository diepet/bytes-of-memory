#!/usr/bin/perl

%functions = (
	      'a' => 'InsertProc',
	      'd' => 'RemoveProc',
	      's' => 'SearchProc',
	      'l' => 'ListTupleProc',
	      );

unless (@ARGV == 4 && $functions{$ARGV[0]}) {
    print "usage: archive.pl [a|d|s|l] <file attributes> <file keys> <file archive>\n";
    exit;
}

open(F_ATTR, $ARGV[1]) or die "Attributes file $ARGV[1] does not exist\n";
open(F_KEYS, $ARGV[2]) or die "Keys file $ARGV[2] does not exist\n";
open(F_ARCHIVE, $ARGV[3]) or die "Archive file $ARGV[3] does not exist\n";

chomp($separator = <F_ATTR>);
$separator = "\n" unless $separator;
chomp($t_separator = <F_ATTR>);
$t_separator = "\n" unless $t_separator;
chomp($attrondisk = <F_ATTR>);
@attrondisk = split($separator, $attrondisk);
chomp($attronout = <F_ATTR>);
@attronout = split($separator, $attronout);

chomp(@keys_attr = <F_KEYS>);

$/ = $t_separator;
chomp(@archive = <F_ARCHIVE>);
$/ = "\n";

close F_ATTR;
close F_KEYS;
close F_ARCHIVE;

$name_func = $functions{$ARGV[0]};
&$name_func;




sub InsertProc {
# costruzione hash in base alla chiave primaria e della 
# lista degli attributi della chiave primaria
    $primary_key_attr = $keys_attr[0];
    MakeHashFromKeyAttributes($primary_key_attr);
    @primary_key_attr = split($separator, $primary_key_attr);

# input nuova tupla da inserire
    @tuple = ();
    foreach $attribute (@attrondisk) {
	print "Insert $attribute: ";
	chomp($$attribute = <STDIN>);
	@tuple = (@tuple, $$attribute);
    }
    $tuple = join($separator, @tuple);

# costruzione chiave primaria dalla nuova tupla inserita andando
# a leggere i valori delle nuove variabili costruite precedentemente
# con $$attribute
    @key = ();
    foreach $key_attr (@primary_key_attr) {
	@key = (@key, $$key_attr);
    }
    $key = join($separator, @key);

# controllo sull'esistenza di una tupla associata alla nuova chiave
    if ($$primary_key_attr{$key}) {
	my $tuple_present = $$primary_key_attr{$key};
	my @tuple_present = split($separator, $tuple_present);
	print "Already present: @tuple_present\n";
	return ;
    }
# aggiunta nuova tupla
    open(F_ARCHIVE, ">>$ARGV[3]") or 
	die "Archive file $ARGV[3] does not exist\n";
    print F_ARCHIVE "$tuple$t_separator";
    close F_ARCHIVE;
    print "Add complete!\n";
}

sub RemoveProc {
# scelta degli attributi della chiave di ricerca delle tuple da cancellare
    print "Search records to delete for:\n";
    $list_keys_of_search = ChooseKeysOfSearch();
    my @choose = split($separator, $list_keys_of_search);
    
# input attributi su cui ricercare le tuple da cancellare
    foreach my $key_of_search (@choose) {
	print "Insert $key_of_search: ";
	chomp ($$key_of_search = <STDIN>);
    }

# costruzione chiave
    my @key = ();
    foreach my $key_attr (@choose) {
	@key = (@key, $$key_attr);
    }
    my $key = join($separator, @key);

# verifica della presenza di una o più tuple sull'hash corrispondente
    my $result = Search($list_keys_of_search, $key);

    print "Search terminated with no success\n" and return unless $result;
    
    @result = split($t_separator, $result);
    print "\t", join("\t", @attronout), "\n";
    my $i = 0;
    while($result[$i]) {
	print $i + 1, ". \t";
	my @tuple = split($separator, $result[$i]);
	foreach my $attribute (@attrondisk) {
	    $$attribute = shift @tuple;
	}
	foreach my $attribute (@attronout) {
	    print "$$attribute\t";
	}
	print "\n";
	$i++;
    }

# input tuple da cancellare
    print 'I want to delete: ';
    chomp($remove = <STDIN>);
#    @remove = (($remove eq "all") && (0 .. $#result)) ||
#	      split(' ', $remove);
    if($remove eq "all") {
	@remove = (0 .. $#result);
    } else {
	@remove = split(' ', $remove);
    }    
#    print "@remove \n";
    @tuple_to_remove = ();
    foreach $tuple_to_remove (@remove) {
	@tuple_to_remove = (@tuple_to_remove, $result[$tuple_to_remove - 1]);
    }
    @tuple_to_remove_by_pk = GetPrimaryKeys(@tuple_to_remove);
    DeleteTuple(@tuple_to_remove_by_pk);
    print "Delete complete!\n";
}

sub SearchProc {
# scelta degli attributi della chiave di ricerca
    print "Make a search for:\n";
    $list_keys_of_search = ChooseKeysOfSearch();
    my @choose = split($separator, $list_keys_of_search);

# input attributi su cui ricercare
    foreach my $key_of_search (@choose) {
	print "Insert $key_of_search: ";
	chomp ($$key_of_search = <STDIN>);
    }

# costruzione chiave
    my @key = ();
    foreach my $key_attr (@choose) {
	@key = (@key, $$key_attr);
    }
    my $key = join($separator, @key);

# verifica della presenza di una o più tuple sull'hash corrispondente
    my $result = Search($list_keys_of_search, $key);

    print "Search terminated with no success\n" and return unless $result;

# stampa tuple trovate
    my @result = split($t_separator, $result);
    print join("\t", @attronout), "\n";
    while(@result) {
	my @tuple = split($separator, shift @result);
	foreach my $attribute (@attrondisk) {
	    $$attribute = shift @tuple;
	}
	foreach my $attribute (@attronout) {
	    print "$$attribute\t";
	}
	print "\n";
    }
}    

sub ListTupleProc {
    print join("\t", @attronout), "\n";
    my $i = 0;
    while(my $tuple = $archive[$i++]) {
	print join("\t", split($separator, $tuple)), "\n";
    }
}

#Costruisce una tabella hash che ha il nome dell'insieme di attributi
#(separatati dal carattere separatore) passatagli come primo argomento.
#Le chiavi della tabella hash sono i valori (separati sempre dal carattere
#separatore) letti in ogni attributo sull'insieme di attributi passato.
#I valori della tabella hash sono uno o più tuple (separate dallo "\n").
sub MakeHashFromKeyAttributes {
    my $key_attributes = $_[0];
    my $tuple;

    %$key_attributes = ();
    my @list_key_attr = split($separator, $key_attributes);
    foreach $tuple (@archive) {
	my @tuple = split($separator, $tuple);
	foreach $attribute (@attrondisk) {
	    $$attribute = shift @tuple;
	}
	my @key = ();
	foreach $key_attr_curr (@list_key_attr) {
	    @key = (@key, $$key_attr_curr);
	}
	my $key = join($separator, @key);
	$$key_attributes{$key} = $$key_attributes{$key}.$tuple.$t_separator;
    }    
}


# Search(<insieme d'attributi su cui cercare>, <chiave di ricerca>)
# Entrambi gli insieme sono degli scalari, e gli elementi dei due insiemi
# sono separati dal carattere separatore.
sub Search
{
# costruzione tabella hash per la chiave di ricerca richiesta
    my $list_key_attr = $_[0];
    my $key = $_[1];
    MakeHashFromKeyAttributes($list_key_attr);

    return $$list_key_attr{$key};
}

sub ChooseKeysOfSearch {
    my $i = 1;
    foreach my $list_key_attr (@keys_attr) {
	print $i++, '. ', join(', ', split($separator, $list_key_attr)), "\n";
    }
    print "Choose: ";
    my $choose = int(<STDIN>);
    return $keys_attr[$choose - 1];   
}

# Restituisce i valori delle chiavi primarie di ogni singola tupla
# presente nella lista di tuple passata alla funzione.
sub GetPrimaryKeys {
    my @list_values_primary_key = ();
    my $primary_key = $keys_attr[0];
    my @primary_key = split($separator, $primary_key);

    foreach my $tuple (@_) {
	@tuple = split($separator, $tuple);
	foreach my $attribute (@attrondisk) {
	    $$attribute = shift @tuple;
	}
	my @values_primary_key = ();
	foreach my $attr_of_primary_key (@primary_key) {
	    @values_primary_key = (@values_primary_key, $$attr_of_primary_key);
	}
	$values_primary_key = join($separator, @values_primary_key);
	@list_values_primary_key = (@list_values_primary_key, 
				    $values_primary_key);
    }
    return @list_values_primary_key;
}

# riceve una lista di chiavi primarie e cancella ogni tupla rappresentata
# da ogni chiave primaria nella lista.
sub DeleteTuple {
    $primary_key_attr = $keys_attr[0];
    MakeHashFromKeyAttributes($primary_key_attr);

    foreach my $values_pk (@_) {
	delete $$primary_key_attr{$values_pk};
    }
    open(F_ARCHIVE, ">$ARGV[3]");
    foreach my $tuple (keys %$primary_key_attr) {
	print F_ARCHIVE "$$primary_key_attr{$tuple}";
    }
    close F_ARCHIVE;

    @archive = ();
    open(F_ARCHIVE, $ARGV[3]) or die "Archive file $ARGV[3] does not exist\n";
    $/ = $t_separator;
    chomp(@archive = <F_ARCHIVE>);
    $/ = "\n";
    close F_ARCHIVE;
}
