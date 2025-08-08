#!/usr/bin/env bash
# 42-Pipex mandatory tests – tuned for "Pipex (copy)"
set -u

# --- config ---------------------------------------------------------------
PIPEX="/home/jgueon/Pipex (copy)/pipex"   # absolute path with spaces
TMPDIR="/tmp/pipex_test_$$"
mkdir -p "$TMPDIR"
cd "$TMPDIR"
trap 'cd /; rm -rf "$TMPDIR"' EXIT INT TERM

# --- helpers ------------------------------------------------------------
PASS="✅"
FAIL="❌"
expect_status() { local cmd="$1" expected="$2"; shift; "$cmd" "$@" >/dev/null 2>&1; local st=$?; [ $st -eq $expected ] && echo "$PASS" || echo "$FAIL (got $st, want $expected)"; }

echo "Running mandatory tests in $(pwd)..."

# 1. Happy path
echo -e "a\nb\nc" > in
"$PIPEX" in "grep b" "wc -l" out
cmp -s <(tr -d '[:space:]' < out) <(echo -n "1") && echo "$PASS happy path" || echo "$FAIL happy path"

# 2. Wrong argument count
expect_status "$PIPEX" 127 in cmd1 cmd2 && echo "$PASS wrong argc" || echo "$FAIL wrong argc"

# 3. Missing input file
expect_status "$PIPEX" 127 no_such_file "cat" "wc" out && echo "$PASS missing input" || echo "$FAIL missing input"

# 4. Input permission denied
touch badfile && chmod 000 badfile
expect_status "$PIPEX" 127 badfile "cat" "wc" out && echo "$PASS EACCES input" || echo "$FAIL EACCES input"
chmod 600 badfile

# 5. Output permission denied
mkdir -p nodir && chmod 000 nodir
expect_status "$PIPEX" 1 in "cat" "wc" nodir/out && echo "$PASS EACCES output" || echo "$FAIL EACCES output"
chmod 755 nodir && rm -rf nodir

# 6. Invalid command
expect_status "$PIPEX" 1 in "no_such_cmd_42" "wc" out && echo "$PASS invalid cmd" || echo "$FAIL invalid cmd"

# 7. Exit-status propagation (right-hand command)
expect_status "$PIPEX" 1 in "cat" "sh -c 'exit 42'" out && echo "$PASS status propagate" || echo "$FAIL status propagate"

# 8. Absolute-path command
echo -e "1\n2\n3" > in2
"$PIPEX" in2 "/bin/cat" "wc -l" out2
cmp -s <(tr -d '[:space:]' < out2) <(echo -n "3") && echo "$PASS absolute path" || echo "$FAIL absolute path"

echo "All mandatory tests completed."