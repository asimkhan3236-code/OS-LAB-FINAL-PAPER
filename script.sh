#!/bin/bash
read -p "Enter filename: " filename

if [[ -f "$filename" ]]; then
    cat -- "$filename"
else
    echo "File not found"
fi
