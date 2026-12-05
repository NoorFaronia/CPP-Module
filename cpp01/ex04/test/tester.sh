
#!/bin/bash

# ==========================================
# CPP Module 01 - ex04
# Sed is for losers
# ==========================================

EXEC="../Sed_is_for_losers"

PASS=0
FAIL=0
TOTAL=0

GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[0;33m'
RESET='\033[0m'

mkdir -p tester_tmp
cd tester_tmp || exit 1

pass() {
    echo -e "${GREEN}[PASS]${RESET} $1"
    PASS=$((PASS + 1))
}

fail() {
    echo -e "${RED}[FAIL]${RESET} $1"
    FAIL=$((FAIL + 1))
}

run_test() {
    local name="$1"
    local content="$2"
    local s1="$3"
    local s2="$4"
    local expected="$5"

    TOTAL=$((TOTAL + 1))

    printf '%s' "$content" > input.txt
    printf '%s' "$expected" > expected.txt

    rm -f input.txt.replace

    "$EXEC" input.txt "$s1" "$s2" >/dev/null 2>&1
    status=$?

    if [ "$status" -ne 0 ]; then
        fail "$name (program error)"
        return
    fi

    if [ ! -f input.txt.replace ]; then
        fail "$name (output missing)"
        return
    fi

    if cmp -s expected.txt input.txt.replace; then
        pass "$name"
    else
        fail "$name (wrong output)"
        echo "Expected:"
        cat -A expected.txt
        echo "Actual:"
        cat -A input.txt.replace
    fi
}

run_error_test() {
    local name="$1"
    shift

    TOTAL=$((TOTAL + 1))

    "$EXEC" "$@" >/dev/null 2>&1

    if [ $? -ne 0 ]; then
        pass "$name"
    else
        fail "$name (expected error)"
    fi
}

echo "======================================"
echo " BASIC TESTS"
echo "======================================"

run_test "Basic replacement" "hello world" "hello" "hi" "hi world"
run_test "Multiple occurrences" "cat cat cat" "cat" "dog" "dog dog dog"
run_test "Word not found" "hello world" "xyz" "abc" "hello world"
run_test "At beginning" "ABCDEF" "ABC" "X" "XDEF"
run_test "At end" "ABCDEF" "DEF" "X" "ABCX"
run_test "Whole file" "hello" "hello" "X" "X"
run_test "Same strings" "hello hello" "hello" "hello" "hello hello"

echo ""
echo "======================================"
echo " EDGE CASES"
echo "======================================"

run_test "Repeated characters" "aaaaaa" "aa" "b" "bbb"
run_test "Overlapping pattern" "aaaaa" "aa" "b" "bba"
run_test "Banana overlap" "banana" "ana" "X" "bXna"
run_test "Replacement grows" "abcabc" "abc" "123456" "123456123456"
run_test "Replacement shrinks" "123456123456" "123456" "X" "XX"
run_test "Empty replacement" "hello world" "hello" "" " world"
run_test "No matching prefix" "abcdef" "abcdx" "X" "abcdef"
run_test "Case sensitivity" "Hello hello HELLO" "hello" "X" "Hello X HELLO"
run_test "Special characters" 'a+b*a+b' 'a+b' 'X' 'X*X'
run_test "Spaces" "hello   hello" "hello" "X" "X   X"
run_test "Newlines" $'hello\nworld\nhello' "hello" "X" $'X\nworld\nX'
run_test "Tabs" $'hello\tworld\thello' "hello" "X" $'X\tworld\tX'
run_test "Long s2" "abcabc" "abc" "1234567890" "12345678901234567890"

echo ""
echo "======================================"
echo " FILE TESTS"
echo "======================================"

TOTAL=$((TOTAL + 1))
: > empty.txt
rm -f empty.txt.replace
"$EXEC" empty.txt "abc" "X" >/dev/null 2>&1

if [ -f empty.txt.replace ] && [ ! -s empty.txt.replace ]; then
    pass "Empty file"
else
    fail "Empty file"
fi

TOTAL=$((TOTAL + 1))
printf 'original' > original.txt
cp original.txt source.txt

"$EXEC" original.txt "original" "changed" >/dev/null 2>&1

if cmp -s original.txt source.txt; then
    pass "Original file unchanged"
else
    fail "Original file modified"
fi

TOTAL=$((TOTAL + 1))
printf 'hello world' > "file with spaces.txt"
"$EXEC" "file with spaces.txt" "hello" "hi" >/dev/null 2>&1

printf 'hi world' > expected.txt

if [ -f "file with spaces.txt.replace" ] &&
   cmp -s expected.txt "file with spaces.txt.replace"; then
    pass "Filename with spaces"
else
    fail "Filename with spaces"
fi

echo ""
echo "======================================"
echo " INVALID INPUTS"
echo "======================================"

run_error_test "No arguments"
run_error_test "One argument" "input.txt"
run_error_test "Two arguments" "input.txt" "hello"
run_error_test "Too many arguments" "input.txt" "a" "b" "c"
run_error_test "Empty s1" "input.txt" "" "X"
run_error_test "Missing file" "missing.txt" "a" "b"

TOTAL=$((TOTAL + 1))
mkdir -p directory.txt
"$EXEC" directory.txt "a" "b" >/dev/null 2>&1

if [ $? -ne 0 ]; then
    pass "Directory instead of file"
else
    fail "Directory instead of file"
fi

echo ""
echo "======================================"
echo " STRESS TESTS"
echo "======================================"

TOTAL=$((TOTAL + 1))
python3 -c "print('a' * 1000000, end='')" > large.txt

"$EXEC" large.txt "a" "b" >/dev/null 2>&1

if [ -f large.txt.replace ] &&
   [ "$(wc -c < large.txt.replace)" -eq 1000000 ]; then
    pass "1 million replacements"
else
    fail "1 million replacements"
fi

TOTAL=$((TOTAL + 1))
python3 -c "print('abc' * 100000, end='')" > large2.txt

"$EXEC" large2.txt "abc" "XYZ123" >/dev/null 2>&1

if [ -f large2.txt.replace ] &&
   [ "$(wc -c < large2.txt.replace)" -eq 600000 ]; then
    pass "Large replacement expansion"
else
    fail "Large replacement expansion"
fi

TOTAL=$((TOTAL + 1))
python3 -c "print('x' * 10000000, end='')" > huge.txt

"$EXEC" huge.txt "x" "y" >/dev/null 2>&1

if [ -f huge.txt.replace ] &&
   [ "$(wc -c < huge.txt.replace)" -eq 10000000 ]; then
    pass "10 MB file"
else
    fail "10 MB file"
fi

TOTAL=$((TOTAL + 1))
python3 -c "print('x' * 100000, end='')" > shrink.txt

"$EXEC" shrink.txt "x" "" >/dev/null 2>&1

if [ -f shrink.txt.replace ] && [ ! -s shrink.txt.replace ]; then
    pass "Large deletion"
else
    fail "Large deletion"
fi

echo ""
echo "======================================"
echo " FINAL RESULTS"
echo "======================================"

echo -e "${GREEN}PASSED: $PASS${RESET}"
echo -e "${RED}FAILED: $FAIL${RESET}"
echo "TOTAL:  $TOTAL"

if [ "$FAIL" -eq 0 ]; then
    echo -e "${GREEN}ALL TESTS PASSED!${RESET}"
else
    echo -e "${RED}SOME TESTS FAILED!${RESET}"
fi

cd ..
exit $((FAIL > 0))

