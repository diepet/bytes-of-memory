#!/usr/bin/perl

use SDBM_File;
use Fcntl;

$file_archive = 'magazzino';
$separator = ':';

@attrondisk = ('code', 'product', 'price', 'available');
@primary_key = ('code');
@other_attr = ('product', 'price', 'available');   

tie(%primary_key, 'SDBM_File', $file_archive, O_CREAT | O_WRONLY | O_TRUNCATE, 
    0777);

%primary_key = (
		'2312' => '2312:Margherita:3:40',
		'5635' => '5635:Quattro Stagioni:4:40',
		'6110' => '6110:Diavola:4:40',
		'9751' => '9751:Miracolo:5:40',
		);

untie %primary_key;

%primary_key = ();
tie(%primary_key, 'SDBM_File', $file_archive, O_RDONLY, 0777);

foreach $pk (keys %primary_key) {
    print "$pk => $primary_key{$pk}\n";
}

untie %primary_key;
