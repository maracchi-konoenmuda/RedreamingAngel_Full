#!/bin/sh
# test_commit_check.sh: puts one fault at a time into a made-up repo, and the commit check has to stop it.
# Run:    sh tests/test_commit_check.sh

hooks=$(cd "$(dirname "$0")/../.githooks" && pwd) || exit 1
place=$(mktemp -d) && trap 'rm -rf "$place"' EXIT
cd "$place" && git init -q . || exit 1
git config user.name tester; git config user.email tester@example.invalid; git config core.autocrlf false
git config core.hooksPath "$hooks"
passed=0; failed=0

good() {   # a small repo with nothing wrong
    git rm -rqf --cached . >/dev/null 2>&1; find . -mindepth 1 -maxdepth 1 ! -name .git -exec rm -rf {} +
    mkdir -p src/5_play tests/5_play
    echo "What is here." > src/5_play/README.md
    echo "int main(void) { return 0; }" > tests/5_play/test_song.c
    printf '/* song.c: plays the song.\n * In:     a file\n * Out:    sound\n * Test:   tests/5_play/test_song.c */\n' > src/5_play/song.c
}
expect() {   # expect stopped|let-through "what it is about" "words in the reason"
    git add -Af . 2>/dev/null
    if said=$(git commit -qm try 2>&1); then got=let-through; git update-ref -d HEAD; else got=stopped; fi
    if [ "$got" = "$1" ] && { [ -z "$3" ] || printf "%s" "$said" | grep -qF -- "$3"; }; then passed=$((passed + 1))
    else failed=$((failed + 1)); echo "FAILED: $2 was $got: $said"; fi
}

good; expect let-through "a repo with nothing wrong" ""
good; mkdir data; echo x > data/notes.txt; expect stopped "a private folder" "private"
good; mkdir screenshots; echo x > screenshots/notes.txt; expect stopped "the folder of screenshots" "private"
good; echo x > "Dance of three.MOTION"; expect stopped "a movement file" "private material"
good; echo x > film.MP4; expect stopped "a film of the dance" "private material"
good; cp "$hooks/../.gitignore" .; mkdir films; echo x > films/film.mp4; git add -A .
if git diff --cached --name-only | grep -q mp4; then failed=$((failed + 1)); echo "FAILED: git took a film along"; else passed=$((passed + 1)); fi
good; echo x > picture.png; expect stopped "a picture" "private material"
good; echo x > hall.OBJ; expect stopped "a part of the game's stage" "private material"
good; echo "{}" > rig.json; expect stopped "where the game has its lamps" "private material"
good; printf 'a\0b' > thing.bin; expect stopped "a file that is not text" "not a text file"
good; head -c 1000001 /dev/zero | tr '\0' 'a' > long.txt; expect stopped "a file too large" "larger than"
good; echo x > notes_final.md; expect stopped "a name with final" "version"
good; echo x > plan-v2.md; expect stopped "a name with v2" "version"
good; echo x > folder.md; echo x > golden.md; expect let-through "names that only contain old" ""
good; echo "int x;" > src/5_play/song.c; expect stopped "code without its opening lines" 'lack "In:"'
good; echo "int x;" > src/5_play/song.cu; expect stopped "CUDA without its opening lines" 'lack "In:"'
good; rm tests/5_play/test_song.c; expect stopped "code whose test is missing" "does not exist"
good; rm src/5_play/README.md; expect stopped "a folder without README" "has no README.md"

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
