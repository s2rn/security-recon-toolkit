use strict;
use warnings;

my $file = shift @ARGV or die "usage: sevcount.pl <findings-file>\n";

open(my $fh, "<", $file) or die "cannot open $file: $!\n";

my %counts = (critical => 0, high => 0, medium => 0, low => 0, info => 0, unknown => 0);
my @order = qw(critical high medium low info unknown);

while (my $line = <$fh>) {
    chomp $line;
    next if $line =~ /^\s*$/;
    if ($line =~ /^\[?(critical|high|medium|low|info)\]?/i) {
        $counts{lc($1)}++;
    } else {
        $counts{unknown}++;
    }
}
close($fh);

my $max = 1;
for my $k (@order) {
    $max = $counts{$k} if $counts{$k} > $max;
}

for my $k (@order) {
    my $bar = "#" x int(($counts{$k} / $max) * 40);
    printf("%-9s %3d %s\n", $k, $counts{$k}, $bar);
}
