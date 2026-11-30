#!/usr/bin/env python3
"""Compare a prebuilt tree made on a GitHub runner with the one sunnypilot made on a device.

  compare.py reference <tree> <device tree>
      <tree> was built here from the same commit as the device tree. Everything has to be the
      same, apart from the few files that never come out the same twice. Fails otherwise:
      then this build environment is not equivalent to a device.

  compare.py report <tree> <device tree> <file listing what this branch changed>
      <tree> is this branch's. Lists what differs, and fails when a compiled file is missing
      or would load other libraries than the device's.
"""
import filecmp
import os
import re
import subprocess
import sys

# Not the same in two builds of the same commit:
NEVER_THE_SAME = [
  # the Kalman filter code is generated with random names for its output arguments
  r".*/locationd/models/generated/[^/]+\.(cpp|h|so)$",
  # lists the commands of this build
  r"compile_commands\.json$",
  # written when the tree is published
  r"openpilot/sunnypilot/common/version\.h$",
]


def files(root: str) -> set[str]:
  found = set()
  for folder, dirs, names in os.walk(root):
    dirs[:] = [d for d in dirs if d != ".git"]
    found.update(os.path.relpath(os.path.join(folder, n), root) for n in names)
  return found


def is_elf(path: str) -> bool:
  if os.path.islink(path) or not os.path.isfile(path):
    return False
  with open(path, "rb") as f:
    return f.read(4) == b"\x7fELF"


def loads(path: str) -> list[str]:
  """What the loader goes by: the libraries a file asks for and where it looks for them."""
  out = subprocess.run(["readelf", "-d", path], capture_output=True, text=True).stdout
  return sorted(line.split(")", 1)[1].strip() for line in out.splitlines()
                if any(tag in line for tag in ("(NEEDED)", "(RUNPATH)", "(RPATH)", "(SONAME)")))


def same(a: str, b: str) -> bool:
  if os.path.islink(a) or os.path.islink(b):
    return os.path.islink(a) and os.path.islink(b) and os.readlink(a) == os.readlink(b)
  return filecmp.cmp(a, b, shallow=False)


def never_the_same(path: str) -> bool:
  return any(re.fullmatch(pattern, path) for pattern in NEVER_THE_SAME)


def group(title: str, items, limit: int = 100) -> None:
  items = sorted(items)
  print(f"::group::{title}: {len(items)}")
  for item in items[:limit]:
    print("  " + item)
  if len(items) > limit:
    print(f"  ... and {len(items) - limit} more")
  print("::endgroup::")


def compare(ours: str, theirs: str):
  a, b = files(ours), files(theirs)
  common = a & b
  differing = sorted(p for p in common if not same(os.path.join(ours, p), os.path.join(theirs, p)))
  return a - b, b - a, common, differing


def check_loading(ours: str, theirs: str, paths) -> bool:
  ok = True
  print("::group::Compiled files: size here / on the device build, and what they load")
  for p in sorted(paths):
    here, device = os.path.join(ours, p), os.path.join(theirs, p)
    identical = "identical" if same(here, device) else "differs"
    if loads(here) == loads(device):
      print(f"  {p}: {identical}, {os.path.getsize(here)} / {os.path.getsize(device)} bytes, loads the same")
    else:
      ok = False
      print(f"::error::{p} asks for other libraries than the device build")
      print("    here:   " + ", ".join(loads(here)))
      print("    device: " + ", ".join(loads(device)))
  print("::endgroup::")
  return ok


def reference(ours: str, theirs: str) -> int:
  only_ours, only_theirs, common, differing = compare(ours, theirs)
  unexpected = [p for p in differing if not never_the_same(p)]
  compiled = [p for p in common if is_elf(os.path.join(ours, p))]

  print(f"Built from the same commit: {len(common)} files in both trees, {len(common) - len(differing)} identical, " +
        f"{len(differing) - len(unexpected)} that never come out the same, {len(unexpected)} that should have.")
  group("Never the same in two builds", [p for p in differing if never_the_same(p)])
  ok = check_loading(ours, theirs, compiled)
  for title, items in (("Only in the device-built prebuilt", only_theirs), ("Only in the tree built here", only_ours),
                       ("Different from the device-built prebuilt", unexpected)):
    if items:
      ok = False
      print(f"::error::{title}: {len(items)}")
      group(title, items)
  if ok:
    print("The build made here from sunnypilot's commit is sunnypilot's prebuilt.")
  else:
    print("::error::This build environment does not reproduce the device-built prebuilt.")
  return 0 if ok else 1


def report(ours: str, theirs: str, changed_list: str) -> int:
  with open(changed_list) as f:
    changed_here = set(f.read().split("\n"))
  only_ours, only_theirs, common, differing = compare(ours, theirs)
  compiled = [p for p in common if is_elf(os.path.join(ours, p))]
  other = [p for p in differing if p not in compiled]

  print(f"{len(common)} files in both trees, {len(common) - len(differing)} identical.")
  group("Only in the device-built prebuilt", only_theirs)
  group("Only in this branch's build", only_ours)
  group("Differing files that this branch changed", [p for p in other if p in changed_here])
  group("Differing files that this branch did not change", [p for p in other if p not in changed_here])
  ok = check_loading(ours, theirs, compiled)

  missing = sorted(p for p in only_theirs if is_elf(os.path.join(theirs, p)))
  if missing:
    ok = False
    print(f"::error::Compiled files of the device-built prebuilt that are missing here: {len(missing)}")
    group("Missing compiled files", missing)
  return 0 if ok else 1


if __name__ == "__main__":
  mode, args = sys.argv[1], sys.argv[2:]
  sys.exit(reference(*args) if mode == "reference" else report(*args))
