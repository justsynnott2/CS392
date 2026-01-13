#!/bin/bash

# *******************************************************************************
#  Author  : Justin Synnott
#  Date    : 2/5/23
#  Description: CS392 - Homework 1
#  Pledge  : I pledge my honor that I have abided by the Stevens Honor System
# ******************************************************************************

# TODO: Fill the header above, and then complete rbin.sh below

readonly directory="/home/$USER/.recycle"
cd /home/$USER

usage(){
    cat << EOF
Usage: rbin.sh [-hlp] [list of files]
   -h: Display this help;
   -l: List files in the recycle bin;
   -p: Empty all files in the recycle bin;
   [list of files] with no other flags,
        these files will be moved to the
        recycle bin.
EOF
}

if [[ ! -d "$directory" ]]; then
    mkdir "$directory"
fi

flag_calls=0
h_call=0
l_call=0
p_call=0
is_error=0

while getopts ":hlp" flag; do
    case "$flag" in
        h)
            flag_calls=$((flag_calls + 1))
            h_call=1
            ;;
        l)  
            flag_calls=$((flag_calls + 1))
            l_call=1
            ;;
        p)
            flag_calls=$((flag_calls + 1))
            p_call=1
            ;;
        *)  
            printf "Error: Unknown option '-$OPTARG'.\n" >&2
            usage
            exit 1;
            ;;
    esac
done

if [[ $flag_calls > 1 && $2 ]]; then
    echo "Error: Too many options enabled." >&2
    usage
    exit 1;
fi

if [[ $h_call -eq 1 || $# -eq 0 ]]; then
    usage
    exit 0;
fi

if [[ $flag_calls -eq 0 ]]; then
    for i in $@;
    do
        if [[ -e "$i" ]]; then
            mv $i "$directory"
        else
            echo "Warning: '$i' not found."
        fi
    done
fi

if [[ $l_call -eq 1 ]]; then
    cd /
    cd "$directory"
    ls -lAF "$directory"
    exit 0;
fi

if [[ $p_call -eq 1 ]]; then
    rm -rf "$directory"*
    exit 0;
fi

