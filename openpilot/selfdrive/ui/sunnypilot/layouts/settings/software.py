"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import subprocess

from openpilot.selfdrive.ui.layouts.settings.software import SoftwareLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.common.hardware import HARDWARE
from openpilot.sunnypilot.system.updated.progress import PROGRESS_PARAM, memory_params
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.widgets import DialogResult
from openpilot.system.ui.widgets.confirm_dialog import ConfirmDialog

from openpilot.system.ui.sunnypilot.widgets.list_view import toggle_item_sp
from openpilot.system.ui.sunnypilot.widgets.tree_dialog import TreeOptionDialog, TreeNode, TreeFolder


DESCRIPTIONS = {
  'disable_updates_offroad': tr_noop(
    "When enabled, automatic software updates will be off.<br><b>This requires a reboot to take effect.</b>"
  ),
  'disable_updates_onroad': tr_noop(
    "Please enable \"Always Offroad\" mode or turn off the vehicle to adjust these toggles."
  )
}


# The parts of an update download, as updated reports them while "downloading..."
PROGRESS_LABELS = {
  "prepare": tr_noop("preparing download..."),
  "download": tr_noop("downloading..."),
  "unpack": tr_noop("unpacking..."),
  "files": tr_noop("updating files..."),
  "lfs": tr_noop("downloading large files..."),
  "submodules": tr_noop("updating submodules..."),
  "agnos": tr_noop("downloading system update..."),
}


def progress_texts(progress) -> tuple[str, str]:
  """What to show for a download in progress: the state with its percentage, and a line of detail.

  ("", "") when there is nothing to show, e.g. for a part this version does not know.
  """
  if not isinstance(progress, dict) or progress.get("step") not in PROGRESS_LABELS:
    return "", ""

  status = tr(PROGRESS_LABELS[progress["step"]])
  if isinstance(progress.get("percent"), int):
    status += f" {progress['percent']}%"

  details = []
  if progress["step"] == "lfs" and progress.get("total"):
    details.append(tr("{} of {} files").format(progress.get("done", 0), progress["total"]))
  if progress.get("item"):
    item_percent = progress.get("item_percent")
    details.append(f"{progress['item']} {item_percent}%" if isinstance(item_percent, int) else str(progress["item"]))
  details += [str(progress[key]) for key in ("size", "speed") if progress.get(key)]
  return status, ", ".join(details)


class SoftwareLayoutSP(SoftwareLayout):
  def __init__(self):
    super().__init__()
    self._progress_params = memory_params()
    self._download_detail = ""
    self.disable_updates_toggle = toggle_item_sp(
      lambda: tr("Disable Updates"),
      description="",
      initial_state=ui_state.params.get_bool("DisableUpdates"),
      callback=self._on_disable_updates_toggled,
    )
    self._scroller.add_widget(self.disable_updates_toggle)

  def _handle_reboot(self, result):
    if result == DialogResult.CONFIRM:
      ui_state.params.put_bool("DisableUpdates", self.disable_updates_toggle.action_item.get_state())
      ui_state.params.put_bool("DoReboot", True)
    else:
      self.disable_updates_toggle.action_item.set_state(ui_state.params.get_bool("DisableUpdates"))

  def _on_disable_updates_toggled(self, enabled):
    dialog = ConfirmDialog(tr("System reboot required for changes to take effect. Reboot now?"), tr("Reboot"), callback=self._handle_reboot)
    gui_app.push_widget(dialog)

  def _on_select_branch(self):
    current_git_branch = ui_state.params.get("GitBranch") or ""
    branches_str = ui_state.params.get("UpdaterAvailableBranches") or ""
    branches = [b for b in branches_str.split(",") if b]
    current_target = ui_state.params.get("UpdaterTargetBranch") or ""
    top_level_branches = [current_git_branch, "release-mici", "release-tizi", "staging", "dev", "master"]

    if HARDWARE.get_device_type() == "tici":
      top_level_branches = ["release-tici", "staging-tici"]
      branches = [b for b in branches if b.endswith("-tici")]

    top_level_nodes = [TreeNode(b, {'display_name': b}) for b in top_level_branches if b in branches]
    remaining_branches = [b for b in branches if b not in top_level_branches]
    prebuilt_nodes = [TreeNode(b, {'display_name': b}) for b in remaining_branches if b.endswith("-prebuilt")]
    non_prebuilt_nodes = [TreeNode(b, {'display_name': b}) for b in remaining_branches if not b.endswith("-prebuilt")]

    folders = [
      TreeFolder("", top_level_nodes),
      TreeFolder(tr("Prebuilt Branches"), prebuilt_nodes),
      TreeFolder(tr("Non-Prebuilt Branches"), non_prebuilt_nodes),
    ]

    def _on_branch_selected(result):
      if result == DialogResult.CONFIRM and self._branch_dialog is not None:
        selection = self._branch_dialog.selection_ref
        if selection:
          ui_state.params.put("UpdaterTargetBranch", selection)
          self._branch_btn.action_item.set_value(selection)
          subprocess.run(["pkill", "-SIGUSR1", "-f", "openpilot.system.updated.updated"], check=False)
      self._branch_dialog = None

    self._branch_dialog = TreeOptionDialog(tr("Select a branch"), folders, current_target, "",
                                           on_exit=_on_branch_selected)

    gui_app.push_widget(self._branch_dialog)

  def _update_download_progress(self):
    downloading = ui_state.params.get("UpdaterState") == "downloading..."
    status, detail = progress_texts(self._progress_params.get(PROGRESS_PARAM) if downloading else None)
    if status:
      self._download_btn.action_item.set_value(status)

    # the detail goes below the row, where a description is shown
    if detail != self._download_detail:
      if detail:
        self._download_btn.set_description(detail)
        self._download_btn.show_description(True)
      else:
        self._download_btn.show_description(False)
        self._download_btn.set_description("")
      self._download_detail = detail

  def _update_state(self):
    super()._update_state()
    self._update_download_progress()
    show_advanced = ui_state.params.get_bool("ShowAdvancedControls")
    self.disable_updates_toggle.action_item.set_enabled(ui_state.is_offroad())
    self.disable_updates_toggle.set_visible(show_advanced)

    disable_updates_desc = tr(DESCRIPTIONS["disable_updates_offroad"] if ui_state.is_offroad() else DESCRIPTIONS["disable_updates_onroad"])
    self.disable_updates_toggle.set_description(disable_updates_desc)
