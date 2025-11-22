#!/usr/bin/perl

use Poll;

$poll = Open Poll('football.poll', 'Che squadra preferisci?',
		 'Napoli', 'Milan',
		 'Inter', 'Roma');

$poll->VoteFor('Napoli', 'Milan', 'Inter', 'Roma');

$poll->PrintPoll();
print join(', ',  $poll->Answers()), "\n";
#$poll->ClosePoll();

#$poll = Open Poll('football.poll');
#$poll->PrintPoll();
#$poll->ClosePoll();
