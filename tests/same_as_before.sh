#!/bin/sh
# same_as_before.sh: says whether the programs still work out, bit by bit, the dance that those of an earlier commit do: both carry out some 2,850 wishes and give weight, and all files that come out are held against each other.
# In:     tests/dense/dense.txt; data/, here or in the main folder; the src/ that lies here; and git, for the earlier commit
# Out:    ends with 0 if every byte is the same, 1 if any is another, and then says by how much, 2 if it could not be done
#         The programs of that commit stay in build/before/ for the next time. The dances, some 1 GB, go again, but for those that differ: it says where they lie.
# Test:   none runs it by itself, as it needs data/. .claude/skills/verify-the-dance-stays-the-same/SKILL.md says how it was seen to fail
# Run:    sh tests/same_as_before.sh            what lies in src/ now, against the last commit
#         sh tests/same_as_before.sh 01974b9    against another one: the last that is known to be right

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 2
stop() { echo "$1"; exit 2; }
here=$(pwd -W)
commit=$(git rev-parse --verify --quiet --short=10 "${1:-HEAD}^{commit}") || stop "there is no commit ${1:-HEAD}"
programs=$(git rev-parse "$commit:src" "$commit:build.cmd" | git hash-object --stdin | cut -c1-10)   # by what they are built from, so that commits that changed only texts share theirs
before=build/before/$programs
data=$here/data
[ -d "$data" ] || data=$(git worktree list --porcelain | sed -n '1s/^worktree //p')/data   # the main folder comes first
[ -d "$data" ] || stop "there is no folder data/, neither here nor in the main folder"
[ ! -d build/fault ] || stop "a fault of tests/try_fault.sh is still in a file: sh tests/try_fault.sh takes it out"

# ---- The programs of both ----

if [ ! -f build/tools/into_code.exe ] || [ -n "$(find src build.cmd -newer build/tools/into_code.exe -print | head -1)" ]; then   # the last program that build.cmd makes
    echo "src/ is newer than build/: building"
    ./build.cmd > build/before_said.txt 2>&1 < /dev/null || { tail -20 build/before_said.txt; stop "it cannot be built"; }
fi
if [ ! -f "$before/built" ]; then
    echo "building the programs of $commit, once"
    # without its tests, which would take most of the time
    rm -rf "build/before/${programs:?}" && mkdir -p "$before" && git archive "$commit" | tar -x -C "$before" && find "$before/tests" -name "test_*" -type f -delete || stop "$commit cannot be taken out of git"
    (cd "$before" && ./build.cmd > said.txt 2>&1 < /dev/null) || { tail -20 "$before/said.txt"; stop "the programs of $commit cannot be built"; }
    touch "$before/built"
fi
if [ -f build/tools/card.dll ]; then echo "with the graphics card"; else echo "WITHOUT the graphics card: no card.dll was built"; fi

# ---- Both dances ----

room=$(mktemp -d) || stop "there is no room for the dances"   # a short path, as a dance allows 127 letters from the data folder
into=$(cygpath -m "$room")
trap 'rm -rf "${room:?}"' EXIT
trap 'exit 2' INT TERM HUP
carry_out() {   # carry_out <tools> <name>: all wishes over the whole song, and then weight for Chorus 1, which is not accepted
    "$1/change.exe" --also-accepted --frames 0-11443 --data "$data" --dance "$here/tests/dense/dense.txt" --into "$into/$2" Intro > "$room/$2.txt" 2>&1 < /dev/null \
        || { tail -5 "$room/$2.txt"; stop "$1/change.exe did not carry the wishes out"; }
    "$1/weigh.exe" --frames 2896-4437 --data "$data" --dance "$into/$2/dense.txt" --into "$into/$2w" "Chorus 1" > "$room/$2w.txt" 2>&1 < /dev/null \
        || { tail -5 "$room/$2w.txt"; stop "$1/weigh.exe did not give them weight"; }
}
carry_out "$here/$before/build/tools" old
carry_out "$here/build/tools" new

# ---- One against the other ----

held() {   # held <ending of both folders> <what it is>: 0 if every file of the one is there in the other, byte for byte
    count=0; others=
    for file in "$room/old$1"/*.dance "$room/old$1"/*.motion; do
        [ -f "$file" ] || continue
        count=$((count + 1))
        cmp -s "$file" "$room/new$1/$(basename "$file")" || others="$others $(basename "$file")"
    done
    [ "$count" -eq 9 ] || stop "$2: there are $count files to hold against each other, and not three dancers in two outfits with their movement"
    [ -n "$others" ] || { echo "$2: the same bytes in all $count files"; return 0; }
    echo "$2: ANOTHER DANCE than that of $commit, in$others"
    build/tools/same.exe all --against "$into/old$1/dense.txt" --dance "$into/new$1/dense.txt" --data "$data" < /dev/null | sed -n '2,11p'
    return 1
}
same=0
held "" "the wishes, all three in both outfits, frames 0 to 11443" || same=1
held w "and given weight, frames 2896 to 4437" || same=1
if [ "$same" -eq 0 ]; then echo "THE SAME as $commit works it out, to the last bit."; exit 0; fi
trap - EXIT
echo "NOT THE SAME. Both lie in $into: old and new with the wishes, oldw and neww with weight. Delete that folder once you have looked."
exit 1
