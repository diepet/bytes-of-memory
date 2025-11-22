package Poll;

use DB_File;
use Fcntl;

$_fcm = '##_';  #first characters members
$_FILEPOLL = $_fcm.'FILEPOLL';
$_QUESTION = $_fcm.'QUESTION';
$_VOTES    = $_fcm.'VOTES';

sub new {
    my $proto = shift;
    my $class = ref($proto) || $proto;

    my $filepoll = shift;
    my $question = shift;
    
    die "Error passing arguments of a Poll object costructor\n"
	unless($filepoll and $question and @_);
    
    my $self = {};

    tie(%$self, 'DB_File', $filepoll, O_CREAT | O_RDWR, 0666)
	or die "Can not tie hash to $filepoll\n";
    
    $self->{$_FILEPOLL} = $filepoll;
    $self->{$_QUESTION} = $question;
    $self->{$_VOTES}    = 0;

    my $answer;
    $self->{$answer} = 0    
	while($answer = shift);

    bless ($self, $class);

    return $self;
}

sub Open {
    my $proto = shift;
    my $class = ref($proto) || $proto;

    my $filepoll;
    
    die "Error passing arguments of a Poll object costructor\n"
	unless($filepoll = shift);
    
    tie(%$self, 'DB_File', $filepoll, O_CREAT | O_RDWR, 0666)
	or die "Can not tie hash to $filepoll\n";
    
    bless ($self, $class);

    return $self;
}


#######################################
## methods to access per-object data ##
#######################################

$_permits = 'FILEPOLL QUESTION VOTES';

sub _access_field {
    my $field = shift;
    my $self = shift;
    return $self->{$_fcm.$field};
}

sub AUTOLOAD {
    my $field = "\U$AUTOLOAD";
    $field =~ s/.*://;  #elimina Poll::

    if(index($_permits, $field) >= 0) {
	_access_field($field, @_);
    } else {
	die "Method $AUTOLOAD called not existing\n";
    }
}

sub Answers {
    my $self = shift;
    my @answers;

    map { push(@answers, $_) unless(_is_a_member($_)); } keys %$self;

    return @answers;
}

sub VoteFor {
    my $self = shift;
    while(my $voted = shift) {
	if(defined $self->{$voted}) {
	    $self->{$voted}++;	    
	    $self->{$_VOTES}++;
	}
    }
    return $self->{$_VOTES};
}

sub PrintPoll {
    my $self = shift;

    print $self->{$_QUESTION}, "\n";
    print '-' x length($self->{$_QUESTION}), "\n";
    
    foreach my $answer (keys %$self) {
	print "$answer --> $self->{$answer}\n"
	    unless(_is_a_member($answer));
    }
    print '-' x length($self->{$_QUESTION}), "\n";
    print "Total votes: $self->{$_VOTES}\n\n";    
}

sub ClosePoll {
    my $self = shift;
    if(tied %$self) { print "CLOSE\n"; untie %$self; }   
}

sub DESTROY {
    my $self = shift;
    print "ENTER DESTROYER\n";
    if(tied %$self) { print "DESTROY\n"; untie %$self; }   
#    untie %$self if(tied %$self);
}

sub _is_a_member {
    my $check = substr $_[0], 0, length($_fcm);
    return $_fcm eq $check;
}

1;  # so the require or use succeeds
