#!/bin/bash
# Запуск: bash tests/run_tests.sh  (з кореня проєкту, після збирання)
pass=0; fail=0
while IFS='|' read -r input expected; do
  actual=$(printf '%s\n' "$input" | ./password_checker | sed 's/^Введіть пароль: //' \
    | grep -E '^(Оцінка:|Порушено правила:|Порушених правил немає|Помилка:)' | sed ':a;N;$!ba;s/\n/ | /g')
  if [ "$actual" == "$expected" ]; then pass=$((pass+1)); echo "OK   [$input]"
  else fail=$((fail+1)); echo "FAIL [$input]"; echo "  очікувалось: $expected"; echo "  отримано:    $actual"; fi
done < tests/cases.txt
echo "Пройдено: $pass, не пройдено: $fail"
[ $fail -eq 0 ]
