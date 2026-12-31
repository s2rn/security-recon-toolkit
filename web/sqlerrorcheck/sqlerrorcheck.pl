use strict;
use warnings;
use IO::Socket::INET;

my @sqlErrorSignatures = (
    qr/you have an error in your sql syntax/i,
    qr/warning: mysql/i,
    qr/unclosed quotation mark after the character string/i,
    qr/quoted string not properly terminated/i,
    qr/pg_query\(\)/i,
    qr/postgresql.*error/i,
    qr/sqlite3?::/i,
    qr/ORA-\d{5}/,
    qr/microsoft ole db provider for sql server/i,
    qr/supplied argument is not a valid mysql/i,
);

sub urlEncode {
    my ($s) = @_;
    $s =~ s/([^A-Za-z0-9\-_.~])/sprintf("%%%02X", ord($1))/ge;
    return $s;
}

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

my $url = shift @ARGV or die "usage: sqlerrorcheck.pl <http://host[:port]/path?param=value>\n";
my ($host, $portPart, $pathAndQuery) = $url =~ m{^(?:https?://)?([^:/]+)(:\d+)?(/.*)?$};
my $port = $portPart ? substr($portPart, 1) : 80;
$pathAndQuery ||= "/";

my @probes = ("'", "\"", "1'", "' OR '1'='1", "1;--");

my $baseline = fetch($host, $port, $pathAndQuery);
my $baselineLen = $baseline ? length($baseline) : 0;

for my $probe (@probes) {
    my $probedPath = $pathAndQuery . (index($pathAndQuery, "?") >= 0 ? "" : "?") . "x=" . urlEncode($probe);
    my $result = fetch($host, $port, $probedPath);
    next unless $result;

    my $matched = 0;
    for my $sig (@sqlErrorSignatures) {
        if ($result =~ $sig) {
            print "probe '$probe': SQL ERROR SIGNATURE MATCHED ($sig)\n";
            $matched = 1;
            last;
        }
    }
    if (!$matched) {
        print "probe '$probe': no SQL error signature (bodyLen=" . length($result) . ", baseline=$baselineLen)\n";
    }
}
