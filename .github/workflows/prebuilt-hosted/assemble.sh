#!/usr/bin/env bash
# usage: assemble.sh <built release tree> <folder with the GPU-compiled files>
#
# Turns a built tree into what a prebuilt branch holds: adds the models and warp kernels that
# only a device can compile, marks the tree as prebuilt and removes what is only needed to build.
# The removals are those of sunnypilot's own prebuilt workflow.
set -euo pipefail

TREE=$1
GPU_FILES=$2

cp "$GPU_FILES"/*.pkl "$TREE/openpilot/selfdrive/modeld/models/"

cd "$TREE"
touch prebuilt
find . -name '*.a' -delete
find . -name '*.o' -delete
find . -name '*.os' -delete
find . -name '*.pyc' -delete
find . -name 'moc_*' -delete
find . -name '__pycache__' -type d -exec rm -rf {} +
find . -name 'SConstruct' -delete
find . -name 'SConscript' -delete
rm -rf .sconsign.dblite Jenkinsfile tools/release/ release/
rm -f openpilot/selfdrive/modeld/models/*.onnx*
rm -f openpilot/sunnypilot/modeld*/models/*.onnx*
find openpilot/third_party/ -name '*x86*' -exec rm -r {} +
find openpilot/third_party/ -name '*Darwin*' -exec rm -r {} +
du -sh .
