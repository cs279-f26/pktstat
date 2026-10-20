#!/bin/sh
# Usage: tests/run.sh ./pktstat
set -u
bin=${1:-./pktstat}
fail=0
tmp=$(mktemp)
HDR='PKTS\001\000\002\000'
check() {  # check <name> <capture bytes, printf format> <expected substring>
    printf "$2" > "$tmp"
    out=$("$bin" "$tmp" 2>&1)
    case $out in
        *"$3"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$3' in: $out"; fail=1 ;;
    esac
}
check empty     "$HDR"                                              'frames 0  bytes 0  bad 0'
check one       "$HDR"'\052\007\003\000abc'                          'type  7 (TELEMETRY)  frames     1  bytes      3'
check two       "$HDR"'\001\001\000\000\001\037\002\000xy'           'type 31 (ALARM)  frames     1'
check unnamed   "$HDR"'\001\003\001\000z'                            'type  3 (?)'
check busiest   "$HDR"'\005\000\000\000\005\000\000\000\006\000\000\000' 'busiest sensor 0x05 (2 frames)'
check truncated "$HDR"'\001\007\010\000abc'                          'bad 1'
check badtype   "$HDR"'\001\100\000\000'                             'bad 1'
check notcap    'NOPE\001\000\000\000'                               'not a capture file'
check version   'PKTS\002\000\000\000'                               'not a capture file'
rm -f "$tmp"
exit $fail
