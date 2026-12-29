use strict;
use warnings;
use IO::Socket::INET;

my %sites = (
    github    => { host => "github.com",    path => "/%s" },
    twitter   => { host => "x.com",         path => "/%s" },
    instagram => { host => "instagram.com", path => "/%s/" },
    reddit    => { host => "reddit.com",    path => "/user/%s" },
    telegram  => { host => "t.me",          path => "/%s" },
);

sub checkPath {
    my ($host, $path) = @_;
    my $sock = IO::Socket::INET->new(
        PeerHost => $host, PeerPort => 80, Proto => "tcp", Timeout => 5,
    ) or return -1;
    print $sock "HEAD $path HTTP/1.0\r\nHost: $host\r\nConnection: close\r\n\r\n";
    my $line = <$sock>;
    close($sock);
    return 0 unless $line;
    my ($status) = $line =~ /^HTTP\/\d\.\d\s+(\d+)/;
    return $status // 0;
}

my $username = shift @ARGV or die "usage: socialcheck.pl <username>\n";

for my $name (sort keys %sites) {
    my $site = $sites{$name};
    my $path = sprintf($site->{path}, $username);
    my $status = checkPath($site->{host}, $path);
    my $verdict = $status == 0 ? "unreachable (needs https/real network)"
                : $status == 404 ? "not found"
                : $status >= 300 && $status < 400 ? "redirect (likely exists or renamed)"
                : "status $status (likely exists)";
    printf("%-10s %-30s %s\n", $name, "http://$site->{host}$path", $verdict);
}
