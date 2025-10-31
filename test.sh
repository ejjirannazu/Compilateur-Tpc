#!/bin/bash

echo ""
echo ""
echo "Good Tests :"
echo ""

pass=0
fail=0
total=0

for test in test/good/*.tpc; do
    echo ""
    echo "$test"
    ./bin/tpcc < "$test"
    result=$?
    if [ $result -eq 0 ]; then
        echo "good"
        pass=$((pass+1))
    else
        echo "failed"
        fail=$((fail+1))
    fi
    total=$((total+1))
done

echo ""
echo ""
echo "Warning Tests:"
echo ""

for test in test/warn/*.tpc; do
    echo ""
    echo "$test"
    ./bin/tpcc < "$test"
    result=$?
    if [ $result -eq 0 ]; then
        echo "good"
        pass=$((pass+1))
    else
        echo "failed"
        fail=$((fail+1))
    fi
    total=$((total+1))
done

echo ""
echo ""
echo "Sem-err Tests:"
echo ""

for test in test/sem-err/*.tpc; do
    echo ""
    echo "$test"
    ./bin/tpcc < "$test"
    result=$?
    echo "Code de retour : $result"
    if [ $result -eq 2 ]; then
        echo "good"
        pass=$((pass+1))
    else
        echo "failed"
        fail=$((fail+1))
    fi
    total=$((total+1))
done


echo ""
echo ""
echo "Syn-err Tests:"
echo ""

for test in test/syn-err/*.tpc; do
    echo ""
    echo "$test"
    ./bin/tpcc < "$test"
    result=$?
    if [ $result -eq 1 ]; then
        echo "good"
        pass=$((pass+1))
    else
        echo "failed"
        fail=$((fail+1))
    fi
    total=$((total+1))
done

echo ""
echo "-----------------------"
echo "--------Summary--------"
echo "-----------------------"
echo "---Pass tests---: $pass"
echo "--Failed tests--: $fail"
echo "------Total------ $total"
score=$((100 * pass / total))
echo "------Score------ $score%"
echo ""