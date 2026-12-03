#!/usr/bin/env bash

function main() {
    for f in part-1-sample-inputs/*; do
        echo -n "$f: "
        ./main $f
    done
    for f in part-2-sample-inputs/*; do
        echo -n "$f: "
        ./main -r $f
    done
}

main
