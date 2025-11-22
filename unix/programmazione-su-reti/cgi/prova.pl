#!/usr/bin/perl

use CGI ':all';
#use CGI::Pretty;
use SDBM_File;
use Fcntl;

print table({-align => 'center', -border => '1'});

print TR('azz');
print TR(td('azz'), td('ul'));
print TR(td('ess'), td('unz'));
print td('caaaa');

print '</table>';
