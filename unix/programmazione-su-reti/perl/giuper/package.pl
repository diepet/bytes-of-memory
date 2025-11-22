#!/usr/bin/perl

package Alpha;
$name = 'primo';

package Beta;
$name = 'secondo';

package Gamma;
$name = 'terzo';

print '$name ',"ha valore $name nel package corrente\n";
print '$name ',"ha valore $Alpha::name nel package Alpha\n";
print '$name ',"ha valore $Beta::name nel package Beta\n";
print '$name ',"ha valore $Gamma::name nel package Gamma\n";
package Alpha;
print '$name ',"ha valore $name nel package corrente\n";

