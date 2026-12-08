import pyray as rl

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.layouts.main import MainLayout, MainState
from openpilot.selfdrive.ui.layouts.sidebar import SIDEBAR_WIDTH

WIDTH, HEIGHT = 2160, 1080


class Drawn:
  """A widget that keeps the rect it was last drawn in."""
  def __init__(self, is_visible=True):
    self.is_visible = is_visible
    self.rect = None

  def set_visible(self, shown):
    self.is_visible = shown

  def render(self, rect):
    self.rect = rect


def make_layout(sidebar_shown):
  """The main layout with the driving view on screen, as the UI starts: its rects are worked out once, then."""
  layout = MainLayout.__new__(MainLayout)
  layout._rect = rl.Rectangle(0, 0, WIDTH, HEIGHT)
  layout._sidebar = Drawn(sidebar_shown)
  layout._current_mode = MainState.ONROAD
  layout._layouts = {MainState.ONROAD: Drawn()}
  layout._update_layout_rects()
  return layout


def drawn_in(layout):
  layout._render_main_content()
  rect = layout._layouts[MainState.ONROAD].rect
  return rect.x, rect.y, rect.width, rect.height


class TestSidebarBesideTheDrivingView(OpenpilotTestCase):
  def test_whole_screen_without_the_sidebar(self):
    for started_shown in (False, True):
      layout = make_layout(started_shown)
      layout._sidebar.is_visible = False
      assert drawn_in(layout) == (0, 0, WIDTH, HEIGHT)
      assert layout._sidebar.rect is None

  def test_beside_a_sidebar_that_was_hidden_when_the_ui_started(self):
    # the ccNC home screen hides the sidebar from the start; a tap on the driving view brings it in
    layout = make_layout(sidebar_shown=False)
    layout._on_onroad_clicked()
    assert layout._sidebar.is_visible
    assert drawn_in(layout) == (SIDEBAR_WIDTH, 0, WIDTH - SIDEBAR_WIDTH, HEIGHT)
    sidebar = layout._sidebar.rect
    assert (sidebar.x, sidebar.y, sidebar.width, sidebar.height) == (0, 0, SIDEBAR_WIDTH, HEIGHT)

  def test_beside_a_sidebar_that_was_shown_when_the_ui_started(self):
    layout = make_layout(sidebar_shown=True)
    assert drawn_in(layout) == (SIDEBAR_WIDTH, 0, WIDTH - SIDEBAR_WIDTH, HEIGHT)

  def test_a_second_tap_gives_the_screen_back(self):
    layout = make_layout(sidebar_shown=False)
    layout._on_onroad_clicked()
    layout._on_onroad_clicked()
    assert drawn_in(layout) == (0, 0, WIDTH, HEIGHT)
