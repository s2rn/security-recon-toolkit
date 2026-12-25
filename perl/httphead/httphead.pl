use strict;
use warnings;
use IO::Socket::INET;

my $target = shift @ARGV or die "usage: httphead.pl <host> [port] [path]\n";
my $port = shift @ARGV || 80;
my $path = shift @ARGV || "/";

my $sock = IO::Socket::INET->new(
    PeerHost => $target,
    PeerPort => $port,
    Proto    => "tcp",
    Timeout  => 5,
) or die "connect failed: $!\n";

print $sock "HEAD $path HTTP/1.0\r\nHost: $target\r\nConnection: close\r\n\r\n";

while (my $line = <$sock>) {
    $line =~ s/[\r\n]+$//;
    last if $line eq "";
    print "$line\n";
}

close($sock);
