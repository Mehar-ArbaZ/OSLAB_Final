#!/bin/bash

echo "Enter filename:"
read filename

if [ -f "$filename" ]
then
    echo "File exists. Contents are:"
    cat "$filename"
else
    echo "File not found"
fi

