use strict;
use warnings;
use Socket;

my $file = shift @ARGV or die "usage: reversedns-bulk.pl <ip-list-file>\n";

open(my $fh, "<", $file) or die "cannot open $file: $!\n";
while (my $line = <$fh>) {
    chomp $line;
    my $ip = $line;
    $ip =~ s/^\s+|\s+$//g;
    next if $ip eq "" || $ip =~ /^#/;

    my $packed = inet_aton($ip);
    if (!$packed) {
        print "$ip -> invalid IP address\n";
        next;
    }

    my $name = gethostbyaddr($packed, AF_INET);
    if ($name) {
        print "$ip -> $name\n";
    } else {
        print "$ip -> no PTR record\n";
    }
}
close($fh);
