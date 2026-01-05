#!/usr/bin/perl
use strict;
use warnings;

print "Content-Type: text/html\n\n";

my $method = $ENV{'REQUEST_METHOD'} || 'NONE';
my $query = $ENV{'QUERY_STRING'} || 'NONE';

print "<html><body>\n";
print "<h1>Perl CGI Test</h1>\n";
print "<p>Method: $method</p>\n";
print "<p>Query: $query</p>\n";
print "</body></html>\n";
