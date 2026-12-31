use strict;
use warnings;

my %encodeTable;
my %decodeTable;
my @letters = ('a'..'z');
for my $i (0..25) {
    my $code = sprintf("%05b", $i);
    $encodeTable{$letters[$i]} = $code;
    $decodeTable{$code} = $letters[$i];
}
# classic Bacon cipher merges I/J and U/V into 24 symbols in the strict variant;
# this implementation uses the simpler 26-letter variant (one code per letter)

my $mode = shift @ARGV;
my $input = shift @ARGV;

if (!defined $mode || !defined $input) {
    die "usage: bacon.pl <encode|decode> <text>\n";
}

if ($mode eq "encode") {
    my @out;
    for my $c (split //, lc($input)) {
        next unless $c =~ /[a-z]/;
        push @out, $encodeTable{$c};
    }
    print join(" ", @out) . "\n";

    print "AB-form: ";
    for my $code (@out) {
        (my $ab = $code) =~ tr/01/AB/;
        print $ab;
    }
    print "\n";
} elsif ($mode eq "decode") {
    (my $clean = $input) =~ s/\s+//g;
    $clean =~ tr/AaBb/0011/;

    my $out = "";
    while (length($clean) >= 5) {
        my $code = substr($clean, 0, 5, "");
        $out .= $decodeTable{$code} // "?";
    }
    print "$out\n";
} else {
    die "mode must be encode or decode\n";
}
