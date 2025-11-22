package corso;
use Exporter;
@ISA = ('Exporter');
@EXPORT = qw(&prenotazioni @studenti);

@studenti = ('Antonio Abate', 'Giovanni Zorzi');
sub prenotazioni { print "Prenotazioni\n";}

1;  #ultima valutazione di una use deve essere non nulla
    #in questo modo siamo al sicuro
