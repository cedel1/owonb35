#!/bin/sh

set -u

binary=${1:-./owonb35}

if [ ! -x "$binary" ]; then
    printf 'Test executable is missing or not executable: %s\n' "$binary" >&2
    exit 1
fi

assert_command() {
    expected_status=$1
    expected_text=$2
    shift 2

    output=$("$binary" "$@" 2>&1)
    actual_status=$?

    if [ "$actual_status" -ne "$expected_status" ]; then
        printf 'Expected exit status %s from %s; got %s. Output: %s\n' \
            "$expected_status" "$*" "$actual_status" "$output" >&2
        exit 1
    fi

    case "$output" in
        *"$expected_text"*) ;;
        *)
            printf 'Expected output to contain %s for %s. Output: %s\n' \
                "$expected_text" "$*" "$output" >&2
            exit 1
            ;;
    esac
}

# Version and help options succeed and print their identifying text.
assert_command 0 'version 1.4.0' -V
assert_command 0 'Client for Owon B35' -h

# An unrecognized option exits with an error and identifies the option.
assert_command 1 'Unknown option --invalid' --invalid

# Recording rejects intervals below one second and non-numeric intervals.
assert_command 1 'Measurement interval must be 1 or more seconds.' -R 0 1
assert_command 1 'Measurement interval must be 1 or more seconds.' -R invalid 1

# Recording rejects counts below the minimum of one, above the maximum, and non-numeric counts.
assert_command 1 'Number of measurements must be between 0 and 10000.' -R 1 0
assert_command 1 'Number of measurements must be between 0 and 10000.' -R 1 10001
assert_command 1 'Number of measurements must be between 0 and 10000.' -R 1 invalid

printf 'CLI tests passed\n'
