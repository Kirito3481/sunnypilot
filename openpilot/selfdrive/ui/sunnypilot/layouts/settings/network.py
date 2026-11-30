"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import threading
import time
import pyray as rl

from openpilot.selfdrive.ui.sunnypilot.layouts.settings.esim import EsimLayout
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.sunnypilot.widgets.list_view import button_item_sp
from openpilot.system.ui.widgets.button import Button, ButtonStyle
from openpilot.system.ui.widgets.network import NetworkUI, PanelType


class NetworkUISP(NetworkUI):
  def __init__(self, wifi_manager):
    super().__init__(wifi_manager)

    self.scan_button = Button(tr("Scan"), self._scan_clicked, button_style=ButtonStyle.NORMAL, font_size=60, border_radius=30)
    self.scan_button.set_rect(rl.Rectangle(0, 0, 400, 100))

    self._scanning = False
    self._wifi_manager.add_callbacks(networks_updated=self._on_networks_updated)

    # eSIM profiles: opened from the advanced panel, where the other cellular settings are
    self._esim_panel = EsimLayout(self._close_esim)
    self._esim_open = False
    self._esim_btn = button_item_sp(lambda: tr("eSIM"), lambda: tr("MANAGE"), callback=self._open_esim)
    advanced_items = self._advanced_panel._scroller
    advanced_items.add_widget(self._esim_btn)
    advanced_items._items.insert(advanced_items._items.index(self._advanced_panel._roaming_btn), advanced_items._items.pop())

  def show_event(self):
    super().show_event()
    self._close_esim()

  def hide_event(self):
    super().hide_event()
    self._close_esim()

  def _open_esim(self):
    if not self._esim_open:
      self._esim_open = True
      self._esim_panel.show_event()

  def _close_esim(self):
    if self._esim_open:
      self._esim_open = False
      self._esim_panel.hide_event()

  def _scan_clicked(self):
    self._scanning = True
    self.scan_button.set_text(tr("Scanning..."))
    self.scan_button.set_enabled(False)

    threading.Thread(target=self._wifi_manager._update_networks, daemon=True).start()
    self._wifi_manager._request_scan()
    self._wifi_manager._last_network_update = time.monotonic()

  def _on_networks_updated(self, networks):
    if self._scanning:
      self._scanning = False
      self.scan_button.set_text(tr("Scan"))
      self.scan_button.set_enabled(True)

  def _render(self, _):
    if self._esim_open:
      self._esim_panel.render(self._rect)
      return

    super()._render(_)

    if self._current_panel == PanelType.WIFI:
      self.scan_button.set_position(self._rect.x, self._rect.y + 20)
      self.scan_button.render()
