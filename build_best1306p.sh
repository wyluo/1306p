#!/bin/bash
#build command "./build_best1306p.sh"

cd "$(dirname "$0")"
./tools/com_sdk/build_cust_cmd.sh best1306p "$@"
