from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.software import PROGRESS_LABELS, progress_texts
from openpilot.sunnypilot.system.updated.progress import GIT_STEPS


class TestUpdateProgressText(OpenpilotTestCase):
  def test_download(self):
    progress = {"step": "download", "percent": 37, "done": 1234, "total": 3333, "size": "12.34 MiB", "speed": "1.23 MiB/s"}
    assert progress_texts(progress) == ("downloading... 37%", "12.34 MiB, 1.23 MiB/s")

  def test_part_that_has_just_begun(self):
    assert progress_texts({"step": "download"}) == ("downloading...", "")
    assert progress_texts({"step": "submodules"}) == ("updating submodules...", "")

  def test_large_files_name_the_current_file(self):
    progress = {"step": "lfs", "percent": 33, "done": 2, "total": 6, "size": "16.00 MiB", "speed": "4.00 MiB/s",
                "item": "big3.bin", "item_percent": 75}
    assert progress_texts(progress) == ("downloading large files... 33%", "2 of 6 files, big3.bin 75%, 16.00 MiB, 4.00 MiB/s")

  def test_large_files_before_git_reports_them(self):
    assert progress_texts({"step": "lfs", "item": "big1.bin", "item_percent": 25}) == ("downloading large files...", "big1.bin 25%")

  def test_system_update_names_the_partition(self):
    assert progress_texts({"step": "agnos", "percent": 23, "item": "system"}) == ("downloading system update... 23%", "system")

  def test_nothing_to_show(self):
    for progress in (None, "", {}, {"step": "something new", "percent": 5}, ["download"]):
      assert progress_texts(progress) == ("", "")

  def test_every_part_updated_reports_has_a_text(self):
    for step in (*GIT_STEPS.values(), "submodules", "agnos"):
      assert step in PROGRESS_LABELS, step
