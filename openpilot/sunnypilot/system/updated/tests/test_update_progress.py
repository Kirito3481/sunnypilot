"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import os
import subprocess
import sys
import tempfile

from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot.system.updated.progress import PROGRESS_PARAM, UpdateProgress, parse_git_progress, parse_lfs_progress, \
                                                         read_lfs_progress, run_with_progress


class FakeParams:
  def __init__(self, broken: bool = False):
    self.values: list[dict] = []
    self.removed = 0
    self.broken = broken

  def put(self, key: str, value: dict, block: bool = False) -> None:
    assert key == PROGRESS_PARAM
    if self.broken:
      raise OSError("no space left on device")
    self.values.append(dict(value))

  def remove(self, key: str) -> None:
    assert key == PROGRESS_PARAM
    self.removed += 1


class Clock:
  def __init__(self):
    self.t = 100.0

  def __call__(self) -> float:
    return self.t


def python(script: str) -> list[str]:
  return [sys.executable, "-c", script]


class TestGitOutput(OpenpilotTestCase):
  def test_download(self):
    assert parse_git_progress("Receiving objects:  37% (1234/3333), 12.34 MiB | 1.23 MiB/s") == {
      "step": "download", "percent": 37, "done": 1234, "total": 3333, "size": "12.34 MiB", "speed": "1.23 MiB/s"}

  def test_size_without_speed(self):
    progress = parse_git_progress("Receiving objects:  5% (150/3010), 512.00 KiB")
    assert (progress["size"], progress["speed"]) == ("512.00 KiB", "")

  def test_what_the_server_does_first(self):
    for title in ("Counting objects", "Compressing objects"):
      progress = parse_git_progress(f"remote: {title}:   1% (31/3011)        ")
      assert (progress["step"], progress["percent"], progress["size"]) == ("prepare", 1, "")

  def test_other_parts(self):
    assert parse_git_progress("Resolving deltas:  80% (800/1000)")["step"] == "unpack"
    assert parse_git_progress("Updating files:   5% (151/3007)")["step"] == "files"
    assert parse_git_progress("Checking out files:  45% (450/1000)")["step"] == "files"
    assert parse_git_progress("Filtering content:  16% (1/6), 38.15 MiB | 4.72 MiB/s")["step"] == "lfs"

  def test_lines_that_are_not_progress(self):
    for line in ("", "remote: Enumerating objects: 3011, done.", "Reset branch 'main'", "From github.com:someone/repo",
                 " * branch            main       -> FETCH_HEAD", "Unknown title:  50% (1/2)", "error: 50% (1/2) of something"):
      assert parse_git_progress(line) is None, line

  def test_lfs_file_line(self):
    assert parse_lfs_progress("download 1/1 4000000/8000000 models/big1.bin") == {"item": "big1.bin", "item_percent": 50}
    assert parse_lfs_progress("download 1/1 0/0 empty.bin") == {"item": "empty.bin", "item_percent": 0}
    assert parse_lfs_progress("checkout 1/1 10/10 big1.bin") is None

  def test_lfs_file_is_read_from_its_end(self):
    with tempfile.TemporaryDirectory() as tmp:
      path = os.path.join(tmp, "lfs")
      assert read_lfs_progress(path) is None  # git-lfs has not started

      with open(path, "w") as f:
        f.write("".join(f"download 1/1 {n * 1000}/8000000 a/first.bin\n" for n in range(2000)))
        f.write("download 1/1 2000000/8000000 b/second.bin\n")
        f.write("download 1/1 2400")  # being written right now
      assert read_lfs_progress(path) == {"item": "second.bin", "item_percent": 25}


class TestUpdateProgress(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.params = FakeParams()
    self.clock = Clock()
    self.tmp = tempfile.TemporaryDirectory()
    self.addCleanup(self.tmp.cleanup)
    self.progress = UpdateProgress(self.params, lfs_file=os.path.join(self.tmp.name, "lfs"), clock=self.clock)

  def test_old_progress_is_cleared_first(self):
    assert self.params.removed == 1
    assert self.params.values == []

  def test_a_new_part_is_shown_at_once(self):
    self.progress.start("download")
    self.progress.git_line("remote: Counting objects:  10% (1/10)")
    self.progress.git_line("Receiving objects:   0% (1/3010)")
    assert [v["step"] for v in self.params.values] == ["download", "prepare", "download"]

  def test_the_same_part_is_reported_once_a_second(self):
    for percent in range(1, 50):
      self.progress.git_line(f"Receiving objects:  {percent}% ({percent}/100)")
      self.clock.t += 0.125
    assert [v["percent"] for v in self.params.values] == [1, 9, 17, 25, 33, 41, 49]

  def test_unchanged_progress_is_not_written_again(self):
    for _ in range(5):
      self.progress.git_line("Receiving objects:  37% (37/100)")
      self.clock.t += 2
    assert len(self.params.values) == 1

  def test_large_files_name_the_file_being_downloaded(self):
    with open(self.progress.lfs_file, "w") as f:
      f.write("download 1/1 6000000/8000000 models/big3.bin\n")
    self.progress.git_line("Filtering content:  33% (2/6), 16.00 MiB | 4.00 MiB/s")
    assert self.params.values[-1] == {"step": "lfs", "percent": 33, "done": 2, "total": 6, "size": "16.00 MiB",
                                      "speed": "4.00 MiB/s", "item": "big3.bin", "item_percent": 75}

  def test_large_files_show_while_git_is_silent(self):
    self.progress.git_line("Updating files: 100% (3007/3007)")
    self.progress.idle()  # nothing from git-lfs yet
    assert [v["step"] for v in self.params.values] == ["files"]

    with open(self.progress.lfs_file, "w") as f:
      f.write("download 1/1 2000000/8000000 big1.bin\n")
    self.progress.idle()
    assert self.params.values[-1] == {"step": "lfs", "item": "big1.bin", "item_percent": 25}

    # what git said about the large files so far is kept
    self.progress.git_line("Filtering content:  16% (1/6), 8.00 MiB | 4.00 MiB/s")
    self.clock.t += 2
    with open(self.progress.lfs_file, "a") as f:
      f.write("download 1/1 4000000/8000000 big2.bin\n")
    self.progress.idle()
    assert self.params.values[-1]["percent"] == 16
    assert self.params.values[-1]["item"] == "big2.bin"

  def test_system_update_names_the_partition(self):
    self.progress.agnos("boot", 1)
    self.progress.agnos("boot", 2)  # within the same second
    self.progress.agnos("system", 1)
    assert self.params.values == [{"step": "agnos", "percent": 1, "item": "boot"}, {"step": "agnos", "percent": 1, "item": "system"}]

  def test_clear(self):
    self.progress.start("download")
    self.progress.clear()
    assert self.params.removed == 2
    self.progress.start("download")  # shown again after a clear
    assert len(self.params.values) == 2

  def test_a_failing_report_does_not_raise(self):
    progress = UpdateProgress(FakeParams(broken=True), lfs_file=self.progress.lfs_file)
    progress.start("download")
    progress.git_line("Receiving objects:  37% (37/100)")
    progress.idle()
    progress.agnos("system", 5)


class TestRunWithProgress(OpenpilotTestCase):
  def setUp(self):
    super().setUp()
    self.params = FakeParams()
    self.tmp = tempfile.TemporaryDirectory()
    self.addCleanup(self.tmp.cleanup)
    self.progress = UpdateProgress(self.params, min_interval=0, lfs_file=os.path.join(self.tmp.name, "lfs"))

  def test_output_is_what_a_terminal_ends_up_showing(self):
    script = r'''
import sys
sys.stderr.write("remote: Counting objects:  50% (5/10)\rremote: Counting objects: 100% (10/10), done.\n")
sys.stderr.write("Receiving objects:  10% (1/10)\rReceiving objects:  60% (6/10), 1.00 MiB | 2.00 MiB/s\r")
sys.stderr.write("Receiving objects: 100% (10/10), 2.00 MiB | 2.00 MiB/s, done.\n")
sys.stderr.flush()
print("From somewhere")
'''
    output = run_with_progress(python(script), None, self.progress)
    assert output == ("remote: Counting objects: 100% (10/10), done.\n" +
                      "Receiving objects: 100% (10/10), 2.00 MiB | 2.00 MiB/s, done.\n" +
                      "From somewhere\n")
    assert [(v["step"], v["percent"]) for v in self.params.values] == [("prepare", 50), ("prepare", 100), ("download", 10),
                                                                      ("download", 60), ("download", 100)]

  def test_carriage_return_before_a_line_feed(self):
    output = run_with_progress(python(r'import sys; sys.stdout.write("first\r\nsecond\r\n\nlast")'), None, self.progress)
    assert output == "first\nsecond\n\nlast\n"

  def test_failure_is_raised_with_the_output(self):
    cmd = python('import sys; print("fatal: unable to access the remote"); sys.exit(3)')
    with self.assertRaises(subprocess.CalledProcessError) as raised:
      run_with_progress(cmd, None, self.progress)
    assert raised.exception.returncode == 3
    assert raised.exception.cmd == cmd
    assert raised.exception.output == "fatal: unable to access the remote\n"

  def test_runs_in_the_given_folder(self):
    output = run_with_progress(python("import os; print(os.getcwd())"), self.tmp.name, self.progress)
    assert os.path.realpath(output.strip()) == os.path.realpath(self.tmp.name)

  def test_git_lfs_reports_through_a_file_while_the_command_is_silent(self):
    script = r'''
import os, time
with open(os.environ["GIT_LFS_PROGRESS"], "w") as f:
  f.write("download 1/1 2000000/8000000 models/big1.bin\n")
time.sleep(0.6)
'''
    run_with_progress(python(script), None, self.progress, idle_interval=0.1)
    assert self.params.values == [{"step": "lfs", "item": "big1.bin", "item_percent": 25}]
    assert not os.path.exists(self.progress.lfs_file)  # not left for the next command to read

  def test_much_output_does_not_block(self):
    output = run_with_progress(python('print("x" * 100 + "\\n" * 1, end=""); print(("y" * 200 + "\\n") * 20000, end="")'), None, self.progress)
    assert len(output.splitlines()) == 20001
