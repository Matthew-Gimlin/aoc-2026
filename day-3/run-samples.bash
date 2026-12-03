#!/usr/bin/env bash

function main() {
    local f
    for f in part-1-sample-inputs/*; do
        echo -n "$f: "
        ./main -1 "$f"
    done
    for f in part-2-sample-inputs/*; do
        echo -n "$f: "
        ./main -2 "$f"
    done
}

main
