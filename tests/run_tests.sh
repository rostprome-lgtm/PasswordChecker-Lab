#!/bin/bash
# Запуск: bash tests/run_tests.sh  (з кореня проєкту, після збирання)
pass=0; fail=0
while IFS='|' read -r input expected; do
  actual=$(printf '%s\n' "$input" | ./password_checker | tail -n1 | sed -e 's/^Введіть пароль: //' -e 's/^Результат: //')
  if [ "$actual" == "$expected" ]; then pass=$((pass+1)); echo "OK   [$input]"
  else fail=$((fail+1)); echo "FAIL [$input]"; echo "  очікувалось: $expected"; echo "  отримано:    $actual"; fi
done < tests/cases.txt
echo "Пройдено: $pass, не пройдено: $fail"
[ $fail -eq 0 ]
