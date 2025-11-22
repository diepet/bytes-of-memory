#!/usr/bin/perl

use IPC::SysV qw(IPC_PRIVATE IPC_EXCL S_IRWXU IPC_CREAT SETVAL GETVAL);

$IPC_KEY = 1234;
$sem = GetSemaphore($IPC_KEY);

Lock($sem);

print "$$: sono entrato nella sezione critica!\n";
sleep($ARGV[0]);

Unlock($sem);

print "$$: sono uscito nella sezione critica!\n";

sub GetSemaphore {
    my $_IPC_KEY = $_[0];

    my $sem = semget($_IPC_KEY, 1, S_IRWXU | IPC_CREAT | IPC_EXCL);

    if(defined($sem)) { 
	semctl($sem, 0, SETVAL, 1);
    } else {
	$sem = semget($_IPC_KEY, 1, S_IRWXU) or
	       die("cannot creat semaphore\n");
    }
    return $sem;
}

sub Lock {
    die "Semaphore trouble: $!\n" unless semop($_[0], pack("s*", 0, -1, 0));
}

sub Unlock {
    die "Semaphore trouble: $!\n" unless semop($_[0], pack("s*", 0, 1, 0));
}

