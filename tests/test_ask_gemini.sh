#!/bin/sh
# test_ask_gemini.sh: ask_gemini.sh with an agy of our own in place of the real one: nothing leaves the computer.
# Run:    sh tests/test_ask_gemini.sh

cd "$(dirname "$0")/.." || exit 1
place=$(mktemp -d) && trap 'rm -rf "$place"' EXIT
passed=0; failed=0
check() { if [ "$1" = 0 ]; then passed=$((passed + 1)); else failed=$((failed + 1)); echo "FAILED: $2; it said: $said"; fi; }

cat > "$place/agy" <<'A'
#!/bin/sh
[ -z "$SILENT" ] || exit "$SILENT"
echo "folder: $(ls | tr '\n' ' ')"
echo "words: $*"
A
chmod +x "$place/agy"
echo x > "$place/Somebody by name.png"; echo x > "$place/b.JPG"; echo x > "$place/notes.txt"
ask() { said=$(AGY="$place/agy" sh tests/ask_gemini.sh "$@" 2>&1); code=$?; }

ask "What is this?" "$place/Somebody by name.png" "$place/b.JPG"
check $code "it asks about two pictures"
printf '%s' "$said" | grep -q "^folder: 1.png 2.JPG answer.txt $"; check $? "these pictures alone lie in the folder, by number"
printf '%s' "$said" | grep -q "Somebody"; [ $? -ne 0 ]; check $? "and their names are not told"
printf '%s' "$said" | tr '\n' ' ' | grep -q "What is this?.*--model gemini-4-carbon-medium --mode plan --sandbox"; check $? "it asks the model that the owner named, which may only look"
ask "What is this?" "$place/notes.txt"; [ $code -ne 0 ]; check $? "what is not a picture is refused"
ask "What is this?" "$place/none.png"; [ $code -ne 0 ]; check $? "and so is one that is not there"
ask "What is this?"; [ $code -ne 0 ]; check $? "and a question without a picture"
SILENT=3; export SILENT; ask "What is this?" "$place/b.JPG"; [ $code -ne 0 ] && printf '%s' "$said" | grep -q "this check is missing"; check $? "without an answer it says that the check is missing"

echo "$passed passed, $failed failed"
[ $failed -eq 0 ]
