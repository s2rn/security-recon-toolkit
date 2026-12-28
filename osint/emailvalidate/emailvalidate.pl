use strict;
use warnings;

my %freeProviders = map { $_ => 1 } qw(
    gmail.com yahoo.com hotmail.com outlook.com aol.com
    protonmail.com icloud.com mail.com gmx.com yandex.com
);

my $input = shift @ARGV or die "usage: emailvalidate.pl <email-or-file>\n";

my @emails;
if (-f $input) {
    open(my $fh, "<", $input) or die "cannot open $input: $!\n";
    @emails = <$fh>;
    close($fh);
} else {
    @emails = ($input);
}

for my $line (@emails) {
    chomp $line;
    my $email = $line;
    $email =~ s/^\s+|\s+$//g;
    next if $email eq "";

    if ($email !~ /^([^\s@]+)@([^\s@]+\.[^\s@]+)$/) {
        print "$email -> INVALID FORMAT\n";
        next;
    }

    my ($local, $domain) = ($1, $2);
    my $domainLower = lc($domain);
    my $kind = $freeProviders{$domainLower} ? "free/consumer provider" : "possibly corporate/custom domain";
    my $hasPlus = $local =~ /\+/ ? "yes (may indicate tagged/disposable address)" : "no";

    print "$email -> local=$local domain=$domainLower kind=$kind plus-tag=$hasPlus\n";
}
