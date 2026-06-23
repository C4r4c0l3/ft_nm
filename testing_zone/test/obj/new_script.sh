#!/usr/bin/env bash

# Check argument
if [ -z "$1" ]; then
    echo "Usage: $0 <file pattern>"
    echo "Example: $0 '*.o'"
    exit 1
fi

# Enable nullglob so the glob expands to nothing if no matches
shopt -s nullglob

# Iterate over files matching the pattern
for file in $1; do
    echo
    echo "======================================="
    echo "File: $file"
    echo "======================================="

    # Run your custom nm
    ../../ft_nm "$file"
    echo "---------------------------------------"

    # Run system nm
    nm "$file"
done

echo

