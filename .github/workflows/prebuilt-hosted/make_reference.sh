#!/usr/bin/env bash
# usage: make_reference.sh <release tree of this branch, not built yet> <destination> <source commit>
#
# Makes the release tree of <source commit>, the commit sunnypilot's device-built prebuilt was
# made from, by undoing in a copy what this branch changed since. Building that tree here must
# give sunnypilot's prebuilt: that is how the build environment is checked.
#
# Run in the checkout. Exits with 2 when the tree cannot be made this way.
set -euo pipefail

TREE=$1
DEST=$2
SOURCE_SHA=$3

# submodules are checked out at this branch's commits only
if ! git diff --quiet "$SOURCE_SHA" HEAD -- $(git config -f .gitmodules --get-regexp 'path$' | cut -d' ' -f2); then
  echo "::warning::A submodule differs from $SOURCE_SHA: the build environment cannot be checked against sunnypilot's prebuilt."
  exit 2
fi

cp -a "$TREE" "$DEST"

git diff --name-status --no-renames "$SOURCE_SHA" HEAD | while IFS=$'\t' read -r status path; do
  case "$status" in
    A)
      rm -f "$DEST/$path"
      ;;
    M)
      # files that are not part of a release are not in the tree
      [ -e "$DEST/$path" ] || continue
      if [ "$(git check-attr filter -- "$path" | sed 's/.*: //')" = "lfs" ]; then
        echo "::warning::$path is a changed LFS file: the build environment cannot be checked against sunnypilot's prebuilt."
        exit 2
      fi
      # keeps the file's mode
      git show "$SOURCE_SHA:$path" > "$DEST/$path"
      ;;
    *)
      echo "::warning::$path was removed or changed type since $SOURCE_SHA: the build environment cannot be checked against sunnypilot's prebuilt."
      exit 2
      ;;
  esac
done
