#!/bin/bash

if [ 1 -gt $# ]
then 
    nb=100
else
    nb=$1
fi

command=$(clear ; make clean; make)

command

echo "Compiling DONE"

error=0

for i in $(seq 1 "$nb")
do
    exec=$(make exec)
    error_illegal=$(make exec | grep ILLEGAL)
    if [ "$error_illegal" != "" ]
    then
	error=$((error + 1))
	echo $(make exec)
    fi
    
done

echo "ON $nb EXECUTION $error error"
