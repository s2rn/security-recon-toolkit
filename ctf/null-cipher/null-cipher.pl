use strict;
use warnings;

my $mode = shift @ARGV;

if (!defined $mode) {
    die "usage: null-cipher.pl <encode|decode-first|decode-last|decode-nth> [n] <message>\n";
}

if ($mode eq "encode") {
    my $secret = shift @ARGV or die "usage: null-cipher.pl encode <secret-word>\n";
    print "Enter your own cover text, one word starting with each secret letter, e.g.:\n";
    for my $c (split //, $secret) {
        print "  [$c]...... \n";
    }
    exit 0;
}

my $position = "first";
if ($mode eq "decode-nth") {
    $position = shift @ARGV;
    $position = "first" unless defined $position;
}
my $message = shift @ARGV or die "message text required\n";

my @words = split(/\s+/, $message);
my $result = "";

for my $word (@words) {
    $word =~ s/[^a-zA-Z]//g;
    next if length($word) == 0;

    my $idx;
    if ($mode eq "decode-first") {
        $idx = 0;
    } elsif ($mode eq "decode-last") {
        $idx = length($word) - 1;
    } elsif ($mode eq "decode-nth") {
        $idx = ($position =~ /^\d+$/) ? $position - 1 : 0;
        $idx = 0 if $idx < 0 || $idx >= length($word);
    } else {
        die "mode must be encode, decode-first, decode-last, or decode-nth\n";
    }

    $result .= substr($word, $idx, 1);
}

print "$result\n";
