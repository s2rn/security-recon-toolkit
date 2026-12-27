use strict;
use warnings;
use IO::Socket::INET;

sub queryWhois {
    my ($domain, $server) = @_;
    my $sock = IO::Socket::INET->new(
        PeerHost => $server, PeerPort => 43, Proto => "tcp", Timeout => 6,
    ) or return "connection to $server failed";
    print $sock "$domain\r\n";
    local $/;
    my $result = <$sock>;
    close($sock);
    return $result // "";
}

my $listFile = shift @ARGV or die "usage: whois-bulk.pl <domain-list-file> [whois-server]\n";
my $server = shift @ARGV || "whois.iana.org";

open(my $fh, "<", $listFile) or die "cannot open $listFile: $!\n";
while (my $domain = <$fh>) {
    chomp $domain;
    $domain =~ s/^\s+|\s+$//g;
    next if $domain eq "" || $domain =~ /^#/;

    my $result = queryWhois($domain, $server);
    my ($registrar) = $result =~ /refer:\s*(\S+)/i;
    my ($status) = $result =~ /status:\s*(\S+)/i;

    print "$domain";
    print "  referred-to=$registrar" if $registrar;
    print "  status=$status" if $status;
    print "\n";
}
close($fh);
