#!/bin/bash

PROG=./Sed_is_for_losers      # غيّر الاسم حسب اسم برنامجك
DIR=test_files
PASS=0
FAIL=0

rm -rf "$DIR" "$DIR.replace"
mkdir -p "$DIR"

ok()   { echo "[OK]   $1"; PASS=$((PASS+1)); }
fail() { echo "[FAIL] $1"; FAIL=$((FAIL+1)); }

# run_test <الاسم> <المحتوى> <s1> <s2> : المقارنة مع sed (للنصوص العادية فقط)
run_test()
{
    local name="$1" content="$2" s1="$3" s2="$4"
    local file="$DIR/$name.txt"

    printf '%b' "$content" > "$file"
    sed "s/$s1/$s2/g" "$file" > "$file.expected"
    rm -f "$file.replace"
    $PROG "$file" "$s1" "$s2" 2>/dev/null

    if cmp -s "$file.replace" "$file.expected"; then ok "$name"; else fail "$name"; fi
}

# run_exact <الاسم> <المحتوى> <s1> <s2> <الناتج المتوقع> : مقارنة بنص تكتبه أنت
run_exact()
{
    local name="$1" content="$2" s1="$3" s2="$4" expected="$5"
    local file="$DIR/$name.txt"

    printf '%b' "$content" > "$file"
    printf '%b' "$expected" > "$file.expected"
    rm -f "$file.replace"
    $PROG "$file" "$s1" "$s2" 2>/dev/null

    if cmp -s "$file.replace" "$file.expected"; then ok "$name"; else fail "$name"; fi
}

# expect_error <الاسم> <الأمر...> : نتوقع قيمة خروج غير صفرية
expect_error()
{
    local name="$1"; shift
    "$@" >/dev/null 2>&1
    if [ $? -ne 0 ]; then ok "$name"; else fail "$name (كان يجب أن يفشل)"; fi
}

echo "=== اختبارات المحتوى (مقارنة مع sed) ==="
run_test normal         "hello world\nhello 42\n"   hello bye
run_test no_match       "abc\ndef\n"                zzz  x
run_test empty_file     ""                          a    b
run_test no_final_nl    "hello\nhello"              hello bye
run_test only_newlines  "\n\n\n"                    a    b
run_test two_final_nl   "aaa\n\n"                   a    b
run_test overlap        "aaaa\n"                    aa   b
run_test s2_empty       "foo bar foo\n"             foo  ""
run_test s2_has_s1      "a a a\n"                   a    aa
run_test s2_contains    "cat\n"                     cat  catcat
run_test s1_whole_line  "hello\n"                   hello world
run_test s1_at_end      "xxhello\n"                 hello Z
run_test s1_at_start    "helloxx\n"                 hello Z
run_test multi_line     "a b\nb a\nab ba\n"         a    X
run_test spaces         "a  b   c\n"                "  " "_"

echo "=== الرموز الخاصة (نصوص حرفية) ==="
run_exact dot_literal     "a.b axb\n"        "."   "X"   "aXb axb\n"
run_exact star_literal    "a*b aab\n"        "*"   "+"   "a+b aab\n"
run_exact slash_literal   "/usr/bin\n"       "/"   "-"   "-usr-bin\n"
run_exact backslash       'a\\b\n'           '\'   "/"   "a/b\n"
run_exact ampersand       "a b\n"            "a"   "&&"  "&& b\n"
run_exact quotes          "say \"hi\"\n"     '"'   "'"   "say 'hi'\n"
run_exact brackets        "[x] [y]\n"        "[x]" "()"  "() [y]\n"
run_exact utf8            "café café\n"      "é"   "e"   "cafe cafe\n"
run_exact tab_char        "a\tb\n"           "$(printf '\t')" "_" "a_b\n"

echo "=== الحدود ==="
run_exact s1_longer       "ab\n"             "abcdef" "X"     "ab\n"
run_exact s1_eq_s2        "hello hello\n"    "hello"  "hello" "hello hello\n"
run_exact s2_long         "a\n"              "a"  "BBBBBBBBBBBBBBBBBBBB" "BBBBBBBBBBBBBBBBBBBB\n"
run_exact cr_lf           "a\r\nb\r\n"       "a"  "X"   "X\r\nb\r\n"
run_exact s1_with_newline "a\nb\n" "$(printf 'a\nb')" "X" "X\n"

echo "=== ملف كبير وسطر طويل ==="
seq 1 100000 > "$DIR/big.txt"
sed "s/1/one/g" "$DIR/big.txt" > "$DIR/big.txt.expected"
$PROG "$DIR/big.txt" 1 one 2>/dev/null
if cmp -s "$DIR/big.txt.replace" "$DIR/big.txt.expected"; then ok big_file; else fail big_file; fi

head -c 200000 /dev/zero | tr '\0' 'a' > "$DIR/long.txt"
sed "s/aa/b/g" "$DIR/long.txt" > "$DIR/long.txt.expected"
$PROG "$DIR/long.txt" aa b 2>/dev/null
if cmp -s "$DIR/long.txt.replace" "$DIR/long.txt.expected"; then ok long_line; else fail long_line; fi

echo "=== سلوك البرنامج ==="
printf 'hello\n' > "$DIR/orig.txt"
$PROG "$DIR/orig.txt" hello bye >/dev/null 2>&1
RET=$?
if [ "$(cat "$DIR/orig.txt")" = "hello" ]; then ok original_untouched; else fail original_untouched; fi
if [ $RET -eq 0 ]; then ok exit_code_zero; else fail exit_code_zero; fi

printf 'hi hi\n' > "$DIR/with space.txt"
$PROG "$DIR/with space.txt" hi yo 2>/dev/null
if [ "$(cat "$DIR/with space.txt.replace" 2>/dev/null)" = "yo yo" ]; then ok filename_with_space; else fail filename_with_space; fi

echo "=== اختبارات الأخطاء ==="
touch "$DIR/x.txt"
expect_error no_args        $PROG
expect_error too_few        $PROG "$DIR/x.txt" a
expect_error too_many       $PROG "$DIR/x.txt" a b c
expect_error empty_s1       $PROG "$DIR/x.txt" "" b
expect_error missing_file   $PROG "$DIR/nope.txt" a b

printf 'secret' > "$DIR/noperm.txt"; chmod 000 "$DIR/noperm.txt"
expect_error no_read_perm   $PROG "$DIR/noperm.txt" a b
chmod 644 "$DIR/noperm.txt"

expect_error is_directory   $PROG "$DIR" a b
if [ ! -e "$DIR.replace" ]; then ok no_output_on_dir; else fail no_output_on_dir; fi

mkdir -p "$DIR/ro"; printf 'x\n' > "$DIR/ro/f.txt"; chmod 555 "$DIR/ro"
expect_error no_write_perm  $PROG "$DIR/ro/f.txt" x y
chmod 755 "$DIR/ro"

# تنظيف
rm -rf "$DIR" "$DIR.replace"

echo "-----------------------"
echo "Passed: $PASS | Failed: $FAIL"
[ $FAIL -eq 0 ]