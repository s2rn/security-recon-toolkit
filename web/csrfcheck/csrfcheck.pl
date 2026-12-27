use strict;
use warnings;
use IO::Socket::INET;

my $url = shift @ARGV or die "usage: csrfcheck.pl <http://host[:port]/form-page>\n";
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

my @forms = $body =~ m{<form\b.*?</form>}gis;
if (!@forms) {
    print "no <form> elements found\n";
    exit 0;
}

my $formNum = 0;
for my $form (@forms) {
    $formNum++;
    my $hasMethodPost = $form =~ /method\s*=\s*["']post["']/i;
    my $hasCsrfField = $form =~ /name\s*=\s*["'][^"']*(?:csrf|token|_token|authenticity)[^"']*["']/i;

    print "form $formNum: method=" . ($hasMethodPost ? "POST" : "GET/unspecified") .
          " csrf-token-field=" . ($hasCsrfField ? "yes" : "NO") . "\n";

    if ($hasMethodPost && !$hasCsrfField) {
        print "  warning: POST form with no obvious CSRF token field\n";
    }
}
