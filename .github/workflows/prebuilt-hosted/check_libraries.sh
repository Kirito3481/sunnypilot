#!/usr/bin/env bash
# usage: check_libraries.sh <prebuilt tree>
#
# Checks inside the mounted AGNOS system ($AGNOS_ROOT) that every compiled file of the tree
# finds the libraries it needs, as it would on the device.
set -euo pipefail

TREE=$1

sudo mount --bind "$TREE" "$AGNOS_ROOT/data/openpilot"
trap 'sudo umount "$AGNOS_ROOT/data/openpilot"' EXIT

sudo chroot "$AGNOS_ROOT" /bin/bash -c '
  cd /data/openpilot
  missing=0
  while IFS= read -r -d "" f; do
    # ldd prints nothing for a file that is not a compiled one. Libraries that are built into
    # the same folder are looked for there.
    out=$(LD_LIBRARY_PATH="$(dirname "$f")" ldd "$f" 2>/dev/null | grep "not found" || true)
    if [ -n "$out" ]; then echo "::error::$f does not find:"; echo "$out"; missing=1; fi
  done < <(find . -type f \( -name "*.so" -o -name "*.so.*" -o -perm -u+x \) -print0)
  [ "$missing" = 0 ] && echo "Every compiled file finds its libraries."
  exit $missing
'
