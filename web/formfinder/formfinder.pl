use strict;
use warnings;
use IO::Socket::INET;

my $url = shift @ARGV or die "usage: formfinder.pl <http://host[:port][/path]>\n";
my ($host, $portPart, $path) = $url =~ m{^(?:https?://)?([^:/]+)(:\d+)?(/.*)?$};
my $port = $portPart ? substr($portPart, 1) : 80;
$path ||= "/";

my $sock = IO::Socket::INET->new(
    PeerHost => $host, PeerPort => $port, Proto => "tcp", Timeout => 6,
) or die "connection failed\n";

print $sock "GET $path HTTP/1.0\r\nHost: $host\r\nConnection: close\r\n\r\n";
local $/;
my $raw = <$sock>;
close($sock);

my (undef, $body) = split(/\r\n\r\n/, $raw, 2);
$body //= "";

my $formCount = 0;
while ($body =~ m{<form\b([^>]*)>}gis) {
    $formCount++;
    my $attrs = $1;
    my ($action) = $attrs =~ /action\s*=\s*["']([^"']*)["']/i;
    my ($method) = $attrs =~ /method\s*=\s*["']([^"']*)["']/i;
    $action //= "(same page)";
    $method //= "GET";
    print "form $formCount: method=$method action=$action\n";
}

while ($body =~ m{<input\b([^>]*)>}gis) {
    my $attrs = $1;
    my ($name) = $attrs =~ /name\s*=\s*["']([^"']*)["']/i;
    my ($type) = $attrs =~ /type\s*=\s*["']([^"']*)["']/i;
    next unless $name;
    $type //= "text";
    print "  input: name=$name type=$type\n";
}

print STDERR "$formCount form(s) found\n";
