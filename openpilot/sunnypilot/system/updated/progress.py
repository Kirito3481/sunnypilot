"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import platform
import re
import select
import subprocess
import tempfile
import time
from collections.abc import Callable

from openpilot.common.params import Params
from openpilot.common.swaglog import cloudlog

# How far an update download is, for the software settings to show. Written by updated while it
# downloads: {"step": ..., "percent": ..., and details that depend on the step}.
PROGRESS_PARAM = "UpdaterProgress"

MIN_INTERVAL = 1.0  # seconds between two reports of the same step
IDLE_INTERVAL = 1.0  # how long a command may print nothing before git-lfs's own progress is looked at

# What git prints while it works, with --progress:
#   "remote: Counting objects:   1% (31/3011)"
#   "Receiving objects:  37% (1234/3333), 12.34 MiB | 1.23 MiB/s"
GIT_PROGRESS = re.compile(
  r"^(?:remote: )?(?P<title>[A-Za-z][A-Za-z ]*): +(?P<percent>\d{1,3})% \((?P<done>\d+)/(?P<total>\d+)\)" +
  r"(?:, (?P<size>[\d.]+ [KMGT]?i?B)(?: \| (?P<speed>[\d.]+ [KMGT]?i?B/s))?)?")
GIT_STEPS = {
  "Counting objects": "prepare",
  "Compressing objects": "prepare",
  "Receiving objects": "download",
  "Resolving deltas": "unpack",
  "Updating files": "files",
  "Checking out files": "files",  # the title before git 2.24
  "Filtering content": "lfs",
}

# What git-lfs writes to the file named by GIT_LFS_PROGRESS for each piece it downloads:
#   "download 1/1 1048576/8000000 models/big.bin"  (direction, file number, bytes of this file, path)
LFS_PROGRESS = re.compile(r"^download \d+/\d+ (?P<done>\d+)/(?P<total>\d+) (?P<name>.+)$")

LINE_END = re.compile(rb"[\r\n]")


def memory_params() -> Params:
  """Params that are kept in memory: the progress changes every second and is of no use after a reboot."""
  return Params("/dev/shm/params") if platform.system() != "Darwin" else Params()


def parse_git_progress(line: str) -> dict | None:
  m = GIT_PROGRESS.match(line.strip())
  if m is None or m["title"] not in GIT_STEPS:
    return None
  return {
    "step": GIT_STEPS[m["title"]],
    "percent": min(int(m["percent"]), 100),
    "done": int(m["done"]),
    "total": int(m["total"]),
    "size": m["size"] or "",
    "speed": m["speed"] or "",
  }


def parse_lfs_progress(line: str) -> dict | None:
  m = LFS_PROGRESS.match(line.strip())
  if m is None:
    return None
  total = int(m["total"])
  return {
    "item": os.path.basename(m["name"]),
    "item_percent": min(int(m["done"]) * 100 // total, 100) if total > 0 else 0,
  }


def read_lfs_progress(path: str) -> dict | None:
  """The file git-lfs is downloading right now, from the end of its progress file."""
  try:
    with open(path, "rb") as f:
      f.seek(0, os.SEEK_END)
      f.seek(max(f.tell() - 1024, 0))
      tail = f.read().decode("utf-8", "replace")
  except OSError:
    return None

  # the last line may still be half written
  for line in reversed(tail.split("\n")[:-1]):
    if (progress := parse_lfs_progress(line)) is not None:
      return progress
  return None


class UpdateProgress:
  """Publishes how far an update download is. Reporting never raises: an update must not fail over it."""

  def __init__(self, params: Params | None = None, min_interval: float = MIN_INTERVAL,
               lfs_file: str | None = None, clock: Callable[[], float] = time.monotonic):
    self._params = params
    self._min_interval = min_interval
    self._clock = clock
    self._last: dict | None = None
    self._last_time = 0.0
    self._lfs: dict = {"step": "lfs"}  # what git last said about the large files of the running command
    self.lfs_file = lfs_file or os.path.join(tempfile.gettempdir(), "updater_lfs_progress")
    self.clear()

  def start(self, step: str) -> None:
    """A new part of the download begins, before there is anything to measure."""
    _report(self._publish, {"step": step}, True)

  def command_started(self) -> None:
    self._lfs = {"step": "lfs"}

  def git_line(self, line: str) -> None:
    """A line of git's output. Lines that are not about progress are ignored."""
    progress = parse_git_progress(line)
    if progress is None:
      return
    if progress["step"] == "lfs":
      self._lfs = progress
      progress = {**progress, **(read_lfs_progress(self.lfs_file) or {})}
    self._publish(progress, now=self._step != progress["step"])

  def idle(self) -> None:
    """The running command has printed nothing for a while: git-lfs may be downloading meanwhile."""
    item = read_lfs_progress(self.lfs_file)
    if item is not None:
      self._publish({**self._lfs, **item}, now=self._step != "lfs")

  def agnos(self, name: str, percent: int) -> None:
    """A system image is being downloaded and written."""
    previous = self._last or {}
    _report(self._publish, {"step": "agnos", "percent": percent, "item": name},
            previous.get("step") != "agnos" or previous.get("item") != name)

  def clear(self) -> None:
    self._last = None
    try:
      self._store().remove(PROGRESS_PARAM)
    except Exception:
      cloudlog.exception("failed to clear the update progress")

  @property
  def _step(self) -> str:
    return self._last["step"] if self._last is not None else ""

  def _store(self) -> Params:
    if self._params is None:
      self._params = memory_params()
    return self._params

  def _publish(self, progress: dict, now: bool = False) -> None:
    t = self._clock()
    if progress == self._last or (not now and t - self._last_time < self._min_interval):
      return
    self._last, self._last_time = progress, t
    try:
      self._store().put(PROGRESS_PARAM, progress, block=True)
    except Exception:
      cloudlog.exception("failed to publish the update progress")


def _report(report: Callable, *args) -> None:
  try:
    report(*args)
  except Exception:
    cloudlog.exception("update progress report failed")


def _remove(path: str) -> None:
  try:
    os.remove(path)
  except OSError:
    pass


def run_with_progress(cmd: list[str], cwd: str | None, progress: UpdateProgress, idle_interval: float = IDLE_INTERVAL) -> str:
  """Run a command like updated's run(), and report git's progress output while it runs.

  Returns the output as a terminal would show it in the end: of a line that git kept
  overwriting while it counted up, only the last state is kept.
  Raises subprocess.CalledProcessError with that output when the command fails.
  """
  _remove(progress.lfs_file)
  _report(progress.command_started)
  env = {**os.environ, "GIT_LFS_PROGRESS": progress.lfs_file}

  lines: list[str] = []
  with subprocess.Popen(cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as proc:
    assert proc.stdout is not None
    fd = proc.stdout.fileno()
    pending = b""
    overwritten = ""  # the last text that ended in a carriage return
    while True:
      ready, _, _ = select.select([fd], [], [], idle_interval)
      if not ready:
        _report(progress.idle)
        continue

      chunk = os.read(fd, 65536)
      pending += chunk
      while (end := LINE_END.search(pending)) is not None:
        text = pending[:end.start()].decode("utf-8", "replace")
        pending = pending[end.end():]
        _report(progress.git_line, text)
        if end.group() == b"\r":
          overwritten = text or overwritten
        else:
          lines.append(text if text.strip() else overwritten)
          overwritten = ""

      if not chunk:
        break

    if pending:
      lines.append(pending.decode("utf-8", "replace"))
    returncode = proc.wait()

  _remove(progress.lfs_file)
  output = "".join(line + "\n" for line in lines)
  if returncode != 0:
    raise subprocess.CalledProcessError(returncode, cmd, output=output)
  return output
