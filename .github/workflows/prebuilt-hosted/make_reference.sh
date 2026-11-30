#!/usr/bin/env bash
# usage: make_reference.sh <release tree of this branch, not built yet> <destination> <source commit>
#
# Makes the release tree of <source commit>, the commit sunnypilot's device-built prebuilt was
# made from, by undoing in a copy what this branch changed since. Building that tree here must
# give sunnypilot's prebuilt: that is how the build environment is checked.
#
# A submodule that this branch has at another commit is undone the same way, file by file, after
# fetching the commit the source had it at from where the source had it.
#
# Run in the checkout. Exits with 2 when the tree cannot be made this way.
set -euo pipefail

TREE=$1
DEST=$2
SOURCE_SHA=$3

cannot() {
  echo "::warning::$1: the build environment cannot be checked against sunnypilot's prebuilt."
  exit 2
}

# undo <repository> <its commit in the source> <its place in the destination> <name for messages>
# Puts the files that the repository changed since that commit back as they were.
undo() {
  local repo=$1 old=$2 dest=$3 label=$4 status path
  while IFS=$'\t' read -r status path; do
    # a submodule of this repository: handled on its own
    [ "$(git -C "$repo" ls-files -s -- "$path" | cut -c1-6)" = "160000" ] && continue
    case "$status" in
      A)
        rm -f "$dest/$path"
        ;;
      M)
        # files that are not part of a release are not in the tree
        [ -e "$dest/$path" ] || continue
        if [ "$(git -C "$repo" check-attr filter -- "$path" | sed 's/.*: //')" = "lfs" ]; then
          cannot "$label$path is a changed LFS file"
        fi
        # keeps the file's mode
        git -C "$repo" show "$old:$path" > "$dest/$path"
        ;;
      *)
        cannot "$label$path was removed or changed type since $SOURCE_SHA"
        ;;
    esac
  done < <(git -C "$repo" diff --name-status --no-renames "$old" HEAD)
}

cp -a "$TREE" "$DEST"

undo . "$SOURCE_SHA" "$DEST" ""

while read -r key path; do
  name=${key#submodule.}
  name=${name%.path}
  here=$(git rev-parse "HEAD:$path")
  there=$(git rev-parse --verify --quiet "$SOURCE_SHA:$path") || cannot "The submodule $path is new since $SOURCE_SHA"
  [ "$here" = "$there" ] && continue

  url=$(git config --blob "$SOURCE_SHA:.gitmodules" --get "submodule.$name.url") || cannot "The source has no address for the submodule $path"
  git -C "$path" fetch --quiet --depth 1 "$url" "$there" || cannot "The submodule $path could not be fetched at $there"
  echo "The submodule $path differs from the source: undoing $(git -C "$path" diff --name-only "$there" HEAD | wc -l) files."
  undo "$path" "$there" "$DEST/$path" "$path/"
done < <(git config -f .gitmodules --get-regexp '^submodule\..*\.path$')
