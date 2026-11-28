find . \( -path ./ext -o -path ./build \) -prune -o \
  -type f \( -iname '*.hpp' -o -iname '*.cpp' \) -print0\
  | xargs -0 clang-format -i