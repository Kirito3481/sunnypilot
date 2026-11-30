#!/usr/bin/env bash
# usage: build_in_agnos.sh <release tree>
#
# Compiles a release tree inside the mounted AGNOS system ($AGNOS_ROOT), at /data/openpilot
# as on the device, so that compiler, headers, libraries and paths are the device's.
set -euo pipefail

TREE=$1

sudo mount --bind "$TREE" "$AGNOS_ROOT/data/openpilot"
trap 'sudo umount "$AGNOS_ROOT/data/openpilot"' EXIT

sudo chroot "$AGNOS_ROOT" /bin/bash -c '
  set -eo pipefail
  source /etc/profile
  set -u
  cd /data/openpilot
  export PYTHONPATH="/data/openpilot:/data/openpilot/msgq_repo:/data/openpilot/opendbc_repo:/data/openpilot/rednose_repo:/data/openpilot/teleoprtc_repo:/data/openpilot/tinygrad_repo"
  export CI=1
  echo "python: $(which python3) $(python3 --version)"
  echo "scons:  $(which scons)"
  clang --version | head -1

  # the same two steps as sunnypilot'"'"'s build on a device
  scons -j2 cache_dir=/scons_cache --minimal openpilot/selfdrive/locationd openpilot/sunnypilot/selfdrive/locationd
  SKIP_TINYGRAD_COMPILE=1 scons -j"$(nproc)" cache_dir=/scons_cache --minimal
'

sudo chown -R "$(id -u):$(id -g)" "$TREE" "$SCONS_CACHE"
