#!/usr/bin/env bash

# Check argument
#if [ -z "$1" ]; then
#    echo "Usage: $0 <file pattern>"
#    echo "Example: $0 '*.o'"
#    exit 1
#fi

# Enable nullglob so the glob expands to nothing if no matches
shopt -s nullglob

# Iterate over files matching the pattern
for file in ./elf_corrupted_*; do
    echo
    echo "======================================="
    echo "File: $file"
    echo "======================================="
    echo "\n"
    # Run your custom nm
    valgrind ./ft_nm "$file"
    echo "---------------------------------------"
    echo "\n"
    # Run system nm
    nm "$file"
    read -p "\nDo you want to verify similarities?\n" yn
    case $yn in
        [Yy]* ) ./new_script_bis.sh ./ft_nm $file; continue;;
        [Nn]* )  continue;;
        * ) echo "Please answer yes or no.";;
    esac
done


