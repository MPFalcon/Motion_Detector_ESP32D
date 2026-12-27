#!/bin/bash

(find . -name *.c & find . -name *.h) | xargs clang-format -i
rm -rf build/ sdkconfig

# EOF
