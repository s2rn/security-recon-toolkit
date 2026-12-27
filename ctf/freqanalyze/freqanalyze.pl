use strict;
use warnings;

my %englishFreq = (
    a=>8.2, b=>1.5, c=>2.8, d=>4.3, e=>12.7, f=>2.2, g=>2.0, h=>6.1, i=>7.0,
    j=>0.15, k=>0.77, l=>4.0, m=>2.4, n=>6.7, o=>7.5, p=>1.9, q=>0.095, r=>6.0,
    s=>6.3, t=>9.1, u=>2.8, v=>0.98, w=>2.4, x=>0.15, y=>2.0, z=>0.074,
);

my $input = shift @ARGV;
if (!defined $input) {
    local $/;
    $input = <STDIN>;
}

my %counts;
my $total = 0;
for my $c (split //, lc($input)) {
    if ($c =~ /[a-z]/) {
        $counts{$c}++;
        $total++;
    }
}

if ($total == 0) {
    die "no alphabetic characters found\n";
}

print "letter  count   observed%   english%   diff\n";
for my $letter ('a'..'z') {
    my $count = $counts{$letter} // 0;
    my $observed = 100.0 * $count / $total;
    my $expected = $englishFreq{$letter};
    my $diff = $observed - $expected;
    printf("  %s      %4d    %5.2f%%      %5.2f%%    %+.2f\n", $letter, $count, $observed, $expected, $diff);
}

print "\ntotal letters analyzed: $total\n";

my @sorted = sort { $counts{$b} <=> $counts{$a} } keys %counts;
print "most frequent letters: " . join(", ", @sorted[0..(4 < $#sorted ? 4 : $#sorted)]) . "\n";
print "(in English, these are often: e, t, a, o, i, n)\n";
