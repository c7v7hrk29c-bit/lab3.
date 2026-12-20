#!/bin/sh
set -eu
temporary_directory=$(mktemp -d)
trap 'rm -rf "$temporary_directory"' EXIT
fail() {
    echo "Проверка не пройдена: $*" >&2
    exit 1
}
bad() {
    status=0
    ./houses "$@" >"$temporary_directory/out" 2>"$temporary_directory/err" || status=$?
    [ "$status" = 1 ] && [ -s "$temporary_directory/err" ] && [ ! -s "$temporary_directory/out" ] || fail "$@"
}
./houses --generate 83 --out="$temporary_directory/h"
[ "$(wc -l < "$temporary_directory/h")" -eq 83 ] || fail generate
sort "$temporary_directory/h" > "$temporary_directory/all"
for method in shell patience; do
    ./houses -s -a "$method" < "$temporary_directory/h" > "$temporary_directory/up"
    ./houses --sort --type=desc --algorithm="$method" -i "$temporary_directory/h" -o "$temporary_directory/down"
    awk -F, 'NR>1 && $4<previous_year {exit 1} {previous_year=$4}' "$temporary_directory/up" || fail asc
    awk -F, 'NR>1 && $4>previous_year {exit 1} {previous_year=$4}' "$temporary_directory/down" || fail desc
    for result in up down; do
        sort "$temporary_directory/$result" > "$temporary_directory/check"
        cmp "$temporary_directory/all" "$temporary_directory/check" || fail records
    done
done
echo "$temporary_directory/h" | ./houses -P > "$temporary_directory/t1"
./houses --print --in="$temporary_directory/h" -o "$temporary_directory/t2"
cmp "$temporary_directory/t1" "$temporary_directory/t2"
[ "$(wc -l < "$temporary_directory/t1")" -eq 84 ] || fail print
bad
bad -g 0
bad -g -1
bad -g 9999999999999999999999999999999
bad -s -P
bad -s -t X
bad -s -i "$temporary_directory/absent"
bad -g 5 -o "$temporary_directory"
bad -s --key=invalid
bad -s -a invalid
bad -P </dev/null
echo 'A,B,панельный,2023,1,0,45,5,nan' | bad -s
echo 'A,B,панельный,2023,3,0,45,5,45.23' | bad -s
echo 'A,B' | bad -s
echo 'Все проверки пройдены.'
