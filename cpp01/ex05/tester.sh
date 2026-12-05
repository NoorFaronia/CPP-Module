#!/bin/bash

PROG=./Harl
PASS=0
FAIL=0
TMP=$(mktemp -d)

ok()   { echo "[OK]   $1"; PASS=$((PASS+1)); }
fail() { echo "[FAIL] $1"; FAIL=$((FAIL+1)); }

DEBUG_MSG="I love having extra bacon for my 7XL-double-cheese-triple-pickle-special-ketchup burger. I really do!"
ERROR_MSG="This is unacceptable! I want to speak to the manager now."

echo "=== مقارنة بايتًا ببايت ==="
# سطر جديد واحد بالضبط في النهاية، بلا مسافات زائدة
printf '%s\n' "$DEBUG_MSG" > "$TMP/exp_debug"
$PROG DEBUG > "$TMP/out_debug" 2>/dev/null
if cmp -s "$TMP/out_debug" "$TMP/exp_debug"; then ok exact_debug; else fail exact_debug; fi

printf '%s\n' "$ERROR_MSG" > "$TMP/exp_error"
$PROG ERROR > "$TMP/out_error" 2>/dev/null
if cmp -s "$TMP/out_error" "$TMP/exp_error"; then ok exact_error; else fail exact_error; fi

for L in DEBUG INFO WARNING ERROR; do
    n=$($PROG $L 2>/dev/null | wc -l)
    if [ "$n" -eq 1 ]; then ok "one_line_$L"; else fail "one_line_$L (lines=$n)"; fi
done

echo "=== المستويات غير الصالحة: stdout فارغ تمامًا (بايتًا) ==="
for BAD in "UNKNOWN" "" " " "DEBUG " " DEBUG" "DEBUGDEBUG" "DEBUG INFO" \
           "debug" "dEBUG" "ERRO" "ERRORS" "0" "-1" "--help" "*" "\$HOME" "é" "DEBUG
"; do
    size=$($PROG "$BAD" 2>/dev/null | wc -c)
    if [ "$size" -eq 0 ]; then ok "invalid[$(printf '%q' "$BAD")]"; else fail "invalid[$(printf '%q' "$BAD")] (bytes=$size)"; fi
done

echo "=== مستوى طويل جدًا ==="
LONG=$(head -c 100000 /dev/zero | tr '\0' 'D')
size=$($PROG "$LONG" 2>/dev/null | wc -c)
if [ "$size" -eq 0 ]; then ok long_level; else fail long_level; fi

echo "=== stdout و stderr ==="
# الخطأ في الوسائط: لا شيء على stdout، ورسالة على stderr
out=$($PROG 2>/dev/null)
err=$($PROG 2>&1 >/dev/null)
if [ -z "$out" ]; then ok usage_stdout_empty; else fail usage_stdout_empty; fi
if [ -n "$err" ]; then ok usage_on_stderr; else fail usage_on_stderr; fi

# المستوى الصالح لا يكتب شيئًا على stderr
err=$($PROG DEBUG 2>&1 >/dev/null)
if [ -z "$err" ]; then ok valid_stderr_empty; else fail valid_stderr_empty; fi

echo "=== ضغط: 2000 استدعاء ==="
cnt=0
for i in $(seq 1 500); do
    for L in DEBUG INFO WARNING ERROR; do
        [ -n "$($PROG $L 2>/dev/null)" ] && cnt=$((cnt+1))
    done
done
if [ $cnt -eq 2000 ]; then ok stress_2000; else fail "stress_2000 (cnt=$cnt)"; fi

echo "=== تسريب الذاكرة ==="
if command -v valgrind >/dev/null; then
    valgrind --leak-check=full --error-exitcode=42 -q $PROG DEBUG >/dev/null 2>&1
    if [ $? -ne 42 ]; then ok valgrind_valid; else fail valgrind_valid; fi
    valgrind --leak-check=full --error-exitcode=42 -q $PROG NOPE >/dev/null 2>&1
    if [ $? -ne 42 ]; then ok valgrind_invalid; else fail valgrind_invalid; fi
else
    echo "[SKIP] valgrind غير مثبت"
fi

echo "=== فحص الكود المصدري (روح التمرين) ==="
if grep -nE "else *if" Harl.cpp >/dev/null; then fail no_else_if; else ok no_else_if; fi
if grep -nE "switch" Harl.cpp >/dev/null; then fail no_switch_in_ex05; else ok no_switch_in_ex05; fi
if grep -nE "\->\*|\.\*" Harl.cpp >/dev/null; then ok uses_member_ptr; else fail uses_member_ptr; fi
if grep -n "’" Harl.cpp main.cpp >/dev/null; then fail no_curly_quotes; else ok no_curly_quotes; fi

echo "=== الدوال الخاصة فعلًا خاصة (يجب أن يفشل الترجمة) ==="
cat > "$TMP/priv.cpp" <<'EOF'
#include "Harl.hpp"
int main() { Harl h; h.debug(); return 0; }
EOF
c++ -std=c++98 -I. -c "$TMP/priv.cpp" -o "$TMP/priv.o" >/dev/null 2>&1
if [ $? -ne 0 ]; then ok debug_is_private; else fail debug_is_private; fi

echo "=== الـ Makefile ==="
make fclean >/dev/null 2>&1
make >/dev/null 2>&1
out=$(make 2>&1)
if echo "$out" | grep -qi "nothing to be done\|up to date"; then ok no_relink; else fail no_relink; fi
touch Harl.hpp
out=$(make 2>&1)
if echo "$out" | grep -q "c++\|g++\|clang"; then ok header_triggers_rebuild; else fail header_triggers_rebuild; fi
if grep -q -e "-Wall" Makefile && grep -q -e "-Wextra" Makefile && grep -q -e "-Werror" Makefile && grep -q -e "-std=c++98" Makefile; then ok strict_flags; else fail strict_flags; fi

rm -rf "$TMP"
echo "-----------------------"
echo "Passed: $PASS | Failed: $FAIL"
[ $FAIL -eq 0 ]