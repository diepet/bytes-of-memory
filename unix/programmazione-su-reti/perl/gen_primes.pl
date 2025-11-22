#!/usr/bin/perl

$file_primes = 'primes.txt';

if(open(FR, $file_primes)) {
    @primes = <FR>;
    close FR;
} else {
    push @primes, 2, 3;
}

while(1) {
    for($n = $primes[-1] + 2; ; $n += 2) {	
	$sup = sqrt($n);
	for($i = 0; $primes[$i] < $sup; $i++) {
	    last unless $n % $primes[$i];
	}
	if($primes[$i] > $sup) {
	    push @primes, $n;
	    print "$n\n";
	    last;
	}
    }
}
