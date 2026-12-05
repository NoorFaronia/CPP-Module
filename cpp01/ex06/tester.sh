#!/bin/bash

PROG=./harlFilter
PASS=0
FAIL=0
TMP=$(mktemp -d)

ok()   { echo "[OK]   $1"; PASS=$((PASS+1)); }
fail() { echo "[FAIL] $1"; FAIL=$((FAIL+1)); }

DEBUG_MSG="I love having extra bacon for my 7XL-double-cheese-triple-pickle-special-ketchup burger. I really do!"
INFO_MSG="I cannot believe adding extra bacon costs more money. You didn't put enough bacon in my burger! If you did, I wouldn't be asking for more!"
WARNING_MSG="I think I deserve to have some extra bacon for free. I've been coming for years, whereas you started working here just last month."
ERROR_MSG="This is unacceptable! I want to speak to the manager now."
DEFAULT_MSG="[ Probably complaining about insignificant problems ]"

D="[ DEBUG ]
$DEBUG_MSG"
I="[ INFO ]
$INFO_MSG"
W="[ WARNING ]
$WARNING_MSG"
E="[ ERROR ]
$ERROR_MSG"

# check <الاسم> <المستوى> <المتوقع>  : مقارنة بايتًا ببايت
check()
{
    local name="$1" level="$2" expected="$3"
    printf '%s\n' "$expected" > "$TMP/exp"
    $PROG "$level" > "$TMP/out" 2>/dev/null
    if cmp -s "$TMP/out" "$TMP/exp"; then ok "$name"; else fail "$name"; fi
}

echo "=== المستويات الصالحة (المستوى وما فوقه) ==="
check debug   "DEBUG"   "$D
$I
$W
$E"
check info    "INFO"    "$I
$W
$E"
check warning "WARNING" "$W
$E"
check error   "ERROR"   "$E"

echo "=== مستويات غير صالحة ==="
for BAD in "UNKNOWN" "" " " "debug" "Info" "DEBUG " " DEBUG" "DEBUGDEBUG" \
           "DEBUG INFO" "ERRO" "ERRORS" "0" "-1" "--help" "*" "é" \
           "I am not sure how tired I am today..."; do
    check "invalid[$(printf '%q' "$BAD")]" "$BAD" "$DEFAULT_MSG"
done

echo "=== عدد الأسطر والعناوين ==="
expected_lines=(8 6 4 2)
i=0
for L in DEBUG INFO WARNING ERROR; do
    n=$($PROG $L 2>/dev/null | wc -l)
    if [ "$n" -eq "${expected_lines[$i]}" ]; then ok "lines_$L"; else fail "lines_$L (lines=$n)"; fi
    i=$((i+1))
done

echo "=== ترتيب العناوين (من الأدنى إلى الأعلى) ==="
order=$($PROG DEBUG 2>/dev/null | grep '^\[ ' | tr -d '\n')
if [ "$order" = "[ DEBUG ][ INFO ][ WARNING ][ ERROR ]" ]; then ok headers_order; else fail headers_order; fi

echo "=== المستوى الأعلى لا يطبع الأدنى ==="
if $PROG ERROR 2>/dev/null | grep -q "DEBUG\|INFO\|WARNING"; then fail error_only; else ok error_only; fi
if $PROG WARNING 2>/dev/null | grep -q "DEBUG\|INFO"; then fail warning_no_lower; else ok warning_no_lower; fi

echo "=== الرسالة الافتراضية: سطر واحد فقط ==="
n=$($PROG "xyz" 2>/dev/null | wc -l)
if [ "$n" -eq 1 ]; then ok default_one_line; else fail "default_one_line (lines=$n)"; fi

echo "=== الوسائط وقيمة الخروج ==="
$PROG DEBUG >/dev/null 2>&1
if [ $? -eq 0 ]; then ok exit_zero_valid; else fail exit_zero_valid; fi
$PROG xyz >/dev/null 2>&1
if [ $? -eq 0 ]; then ok exit_zero_unknown; else fail exit_zero_unknown; fi
$PROG >/dev/null 2>&1
if [ $? -ne 0 ]; then ok no_args_fails; else fail no_args_fails; fi
$PROG DEBUG INFO >/dev/null 2>&1
if [ $? -ne 0 ]; then ok too_many_args_fails; else fail too_many_args_fails; fi

out=$($PROG 2>/dev/null)
err=$($PROG 2>&1 >/dev/null)
if [ -z "$out" ]; then ok usage_stdout_empty; else fail usage_stdout_empty; fi
if [ -n "$err" ]; then ok usage_on_stderr; else fail usage_on_stderr; fi

echo "=== مستوى طويل جدًا ==="
LONG=$(head -c 100000 /dev/zero | tr '\0' 'D')
check long_level "$LONG" "$DEFAULT_MSG"

echo "=== تسريب الذاكرة ==="
if command -v valgrind >/dev/null; then
    for L in DEBUG ERROR NOPE; do
        valgrind --leak-check=full --error-exitcode=42 -q $PROG $L >/dev/null 2>&1
        if [ $? -ne 42 ]; then ok "valgrind_$L"; else fail "valgrind_$L"; fi
    done
else
    echo "[SKIP] valgrind غير مثبت"
fi

echo "=== فحص الكود المصدري ==="
if grep -q "switch" Harl.cpp; then ok uses_switch; else fail uses_switch; fi
if grep -q "default" Harl.cpp; then ok has_default; else fail has_default; fi
if grep -qE "else *if" Harl.cpp; then fail no_else_if; else ok no_else_if; fi
if grep -q "’" Harl.cpp main.cpp; then fail no_curly_quotes; else ok no_curly_quotes; fi

echo "=== الـ Makefile ==="
make fclean >/dev/null 2>&1
out=$(make 2>&1)
if [ -x ./harlFilter ]; then ok binary_name_harlFilter; else fail binary_name_harlFilter; fi
if echo "$out" | grep -q -e "-Wall" && echo "$out" | grep -q -e "-Wextra" && echo "$out" | grep -q -e "-Werror" && echo "$out" | grep -q -e "-std=c++98"; then ok strict_flags; else fail strict_flags; fi
out=$(make 2>&1)
if echo "$out" | grep -qi "nothing to be done\|up to date"; then ok no_relink; else fail no_relink; fi
touch Harl.hpp
out=$(make 2>&1)
if echo "$out" | grep -q "c++\|g++\|clang"; then ok header_triggers_rebuild; else fail header_triggers_rebuild; fi

rm -rf "$TMP"
echo "-----------------------"
echo "Passed: $PASS | Failed: $FAIL"
[ $FAIL -eq 0 ]