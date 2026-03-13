#!/bin/bash

set -e
chmod +x ../cat/tests.sh ../grep/test_func_grep.sh

# CAT tests
cd ../cat
./tests.sh > test_cat_func_result.txt 2>&1

if grep -q "FAILED: 0" ./test_cat_func_result.txt; then
  echo "Tests for cat passed"
else
  echo "Tests for cat failed"
  grep "FAILED:" ./test_cat_func_result.txt
  exit 1
fi

# GREP tests
cd ../grep
./test_func_grep.sh > test_grep_func_result.txt 2>&1

if grep -q "FAIL: 0" ./test_grep_func_result.txt; then
  echo "Tests for grep passed"
else
  echo "Tests for grep failed"
  grep "FAIL:" test_grep_func_result.txt
  exit 1
fi
