use strict;
use warnings;

my $file = shift @ARGV or die "usage: iamgen.pl <policy.json>\n";

open(my $fh, "<", $file) or die "cannot open $file: $!\n";
local $/;
my $text = <$fh>;
close($fh);

my @statements = $text =~ /\{[^{}]*"Effect"[^{}]*\}/gs;

my $num = 0;
for my $stmt (@statements) {
    $num++;
    my ($effect) = $stmt =~ /"Effect"\s*:\s*"([^"]+)"/;
    my $wildcardAction = $stmt =~ /"Action"\s*:\s*"\*"/;
    my $wildcardResource = $stmt =~ /"Resource"\s*:\s*"\*"/;
    my $passRole = $stmt =~ /"Action"\s*:\s*"iam:PassRole"/;

    my @flags;
    push @flags, "wildcard action (*)" if $wildcardAction;
    push @flags, "wildcard resource (*)" if $wildcardResource;
    push @flags, "iam:PassRole without resource scoping" if $passRole && $wildcardResource;

    if (@flags && $effect && $effect eq "Allow") {
        print "statement $num [$effect]: " . join(", ", @flags) . "\n";
    }
}

print STDERR "$num statement(s) analyzed\n";
