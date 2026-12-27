use strict;
use warnings;
use File::Find;
use POSIX qw(strftime);

my $root = shift @ARGV or die "usage: timeliner.pl <directory>\n";

my @entries;
find(sub {
    my $path = $File::Find::name;
    return unless -f $path;
    my @st = stat($path);
    return unless @st;
    push @entries, { path => $path, mtime => $st[9], ctime => $st[10] };
}, $root);

@entries = sort { $a->{mtime} <=> $b->{mtime} } @entries;

for my $e (@entries) {
    my $mtime = strftime("%Y-%m-%d %H:%M:%S", localtime($e->{mtime}));
    my $ctime = strftime("%Y-%m-%d %H:%M:%S", localtime($e->{ctime}));
    print "$mtime (changed $ctime)  $e->{path}\n";
}

print STDERR scalar(@entries) . " files in timeline\n";
