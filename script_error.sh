#!/bin/bash

if [ 1 -gt $# ]
then 
    nb=50
else
    nb=$1
fi

clear
make clean
make

echo "=============="
echo "Compiling DONE"
echo "=============="

nb_error=0
nb_error_valgrind=0
for i in $(seq 1 "$nb")
do
    exec=$(make exec)
    error_illegal=$(echo "$exec" | grep ILLEGAL)
    valgrind_output=$(valgrind --leak-check=full ./install/server -m 4 -M 50 install/astar_player.so install/random_player.so 2>&1)
    valgrind_error=$(echo "$valgrind_output" | grep "All heap blocks were freed")
    
    if [ -n "$error_illegal" ]
    then
        nb_error=$((nb_error + 1))
        echo "$exec"
    fi

    if [ -z "$valgrind_error" ]
    then
        nb_error_valgrind=$((nb_error_valgrind + 1))
        echo "$valgrind_output"
    fi
done


echo
echo "ON $nb EXECUTION $nb_error error, valgrind error : $nb_error_valgrind"
