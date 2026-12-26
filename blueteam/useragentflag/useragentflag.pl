use strict;
use warnings;

my @suspicious = (
    qr/sqlmap/i,
    qr/nikto/i,
    qr/masscan/i,
    qr/nmap/i,
    qr/acunetix/i,
    qr/\bgobuster\b/i,
    qr/python-requests/i,
    qr/curl\//i,
);

my $file = shift @ARGV or die "usage: useragentflag.pl <access-log>\n";
open(my $fh, "<", $file) or die "cannot open $file: $!\n";

my $flagged = 0;
my $total = 0;

while (my $line = <$fh>) {
    chomp $line;
    next if $line =~ /^\s*$/;
    $total++;
    for my $pattern (@suspicious) {
        if ($line =~ $pattern) {
            print "flagged: $line\n";
            $flagged++;
            last;
        }
    }
}
close($fh);

printf("%d of %d lines flagged\n", $flagged, $total);
