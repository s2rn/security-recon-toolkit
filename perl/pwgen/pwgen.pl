use strict;
use warnings;

my $wordlist = shift @ARGV or die "usage: pwgen.pl <wordlist> [count] [words-per-phrase]\n";
my $count = shift @ARGV || 5;
my $perPhrase = shift @ARGV || 4;

open(my $fh, "<", $wordlist) or die "cannot open $wordlist: $!\n";
my @words;
while (my $line = <$fh>) {
    chomp $line;
    $line =~ s/^\s+|\s+$//g;
    push @words, $line if length($line) > 0;
}
close($fh);

die "wordlist is empty\n" if scalar(@words) == 0;

srand();
for (my $i = 0; $i < $count; $i++) {
    my @parts;
    for (my $j = 0; $j < $perPhrase; $j++) {
        my $w = $words[int(rand(scalar(@words)))];
        $w = ucfirst(lc($w));
        push @parts, $w;
    }
    my $digits = int(rand(90)) + 10;
    print join("-", @parts) . "-" . $digits . "\n";
}
