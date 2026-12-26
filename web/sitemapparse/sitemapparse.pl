use strict;
use warnings;
use IO::Socket::INET;

sub fetch {
    my ($host, $port, $path) = @_;
    my $sock = IO::Socket::INET->new(
        PeerHost => $host, PeerPort => $port, Proto => "tcp", Timeout => 6,
    ) or return undef;
    print $sock "GET $path HTTP/1.0\r\nHost: $host\r\nConnection: close\r\n\r\n";
    local $/;
    my $raw = <$sock>;
    close($sock);
    return $raw;
}

my $url = shift @ARGV or die "usage: sitemapparse.pl <http://host[:port][/sitemap.xml]>\n";
my ($host, $portPart, $path) = $url =~ m{^(?:https?://)?([^:/]+)(:\d+)?(/.*)?$};
my $port = $portPart ? substr($portPart, 1) : 80;
$path ||= "/sitemap.xml";

my $raw = fetch($host, $port, $path);
die "fetch failed (http only, no tls)\n" unless $raw;

my ($header, $body) = split(/\r\n\r\n/, $raw, 2);
$body //= "";

my $count = 0;
while ($body =~ m{<loc>\s*(.*?)\s*</loc>}gs) {
    print "$1\n";
    $count++;
}
print STDERR "$count urls found\n";
