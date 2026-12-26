#!/usr/bin/env bash
# Optional development check. Work on disposable copies only.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
temp="$(mktemp -d)"
trap 'rm -rf -- "$temp"' EXIT
mkdir -p "$temp/src" "$temp/obj" "$temp/cross"
cp "$here"/../../Source/*.{c,h,svg,manifest} "$temp/src/"
cp "$here"/{build.sh,coff.py,imports.py,res.py,fixture.c,sample.c} "$temp/cross/"
cp "$here"/actions.c "$temp/obj/"
cp "$temp/src/abi_x64.h" "$temp/cross/win.h"
cd "$temp"
sed -i 's/\r$//' src/balos.manifest
sed -i 's|/tmp/balos-test-|./balos-test-|' cross/fixture.c
opts=(-O1 -g -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -fsanitize=address,undefined -no-pie)
export ASAN_OPTIONS=detect_leaks=0
export UBSAN_OPTIONS=halt_on_error=1
gcc "${opts[@]}" cross/fixture.c -o obj/fixture
./obj/fixture
gcc "${opts[@]}" obj/actions.c -o obj/actions
./obj/actions
gcc "${opts[@]}" cross/sample.c -o obj/sample
for i in 0 1 2 3; do
  for view in home compare menu empty; do
    ./obj/sample "$view" "$i" > "obj/$view-$i.svg"
  done
done
echo "PASS   UI layout and click targets"
if [[ "${1:-}" == "--build" ]]; then
  python3 cross/res.py
  bash cross/build.sh obj/res.obj
  mkdir -p "$here/out"
  cp BalosPluginInstaller.exe src/balos.ico obj/*.svg "$here/out/"
  echo "Win64 cross-build and simulated previews saved in Tools/Linux/out/"
fi
