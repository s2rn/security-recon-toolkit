use strict;
use warnings;

my @watchedDomains = qw(
    facebook.com google.com microsoft.com windowsupdate.com
    apple.com paypal.com amazon.com bankofamerica.com
);

my $path = shift @ARGV || "/etc/hosts";

open(my $fh, "<", $path) or die "cannot open $path: $!\n";

my $lineNo = 0;
my $flagged = 0;

while (my $line = <$fh>) {
    $lineNo++;
    chomp $line;
    my $trimmed = $line;
    $trimmed =~ s/^\s+|\s+$//g;
    next if $trimmed eq "" || $trimmed =~ /^#/;

    my ($ip, @hostnames) = split(/\s+/, $trimmed);
    next unless $ip;

    for my $host (@hostnames) {
        for my $watched (@watchedDomains) {
            if (lc($host) eq $watched || lc($host) =~ /\Q$watched\E$/) {
                my $isLoopback = ($ip eq "127.0.0.1" || $ip eq "::1");
                print "line $lineNo: $host -> $ip" . ($isLoopback ? "  (SINKHOLE/BLOCK pattern, or possible malicious redirect if unexpected)" : "  (redirected to non-loopback IP -- verify this is intentional)") . "\n";
                $flagged++;
            }
        }
    }
}
close($fh);

print "$flagged suspicious entr" . ($flagged == 1 ? "y" : "ies") . " found (checked against a watchlist of commonly-targeted domains)\n";
