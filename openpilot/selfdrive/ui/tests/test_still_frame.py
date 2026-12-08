import time

from openpilot.common.test import OpenpilotTestCase
from openpilot.system.ui.sunnypilot.lib import application
from openpilot.system.ui.sunnypilot.lib.application import STILL_REDRAW_INTERVAL, GuiApplicationExt


class Still:
  """A widget that says of itself whether it stands still."""
  def __init__(self, still=True):
    self.still = still

  def frame_can_wait(self):
    return self.still


def make_app(*widgets):
  app = GuiApplicationExt()
  # what GuiApplication, which the frame loop runs in, holds
  app._nav_stack = list(widgets)
  app._nav_stack_widgets_to_render = 1
  app._mouse_events = []
  app._show_fps = False
  app._show_touches = False
  return app


class TestStillFrame(OpenpilotTestCase):
  def test_first_frame_is_drawn_then_a_still_screen_waits(self):
    app = make_app(Still())
    assert not app._still_frame(10.0)
    assert app._still_frame(10.1)
    assert app._still_frame(10.2)

  def test_a_still_screen_is_drawn_again_after_the_interval(self):
    app = make_app(Still())
    assert not app._still_frame(10.0)
    assert app._still_frame(10.0 + STILL_REDRAW_INTERVAL - 0.01)
    assert not app._still_frame(10.0 + STILL_REDRAW_INTERVAL)
    # and the interval starts anew with that frame
    assert app._still_frame(10.0 + STILL_REDRAW_INTERVAL + 0.5)

  def test_a_widget_that_does_not_say_so_is_always_drawn(self):
    app = make_app(object())
    assert not any(app._still_frame(10.0 + i / 60) for i in range(5))

  def test_a_widget_that_moves_is_drawn(self):
    widget = Still()
    app = make_app(widget)
    assert not app._still_frame(10.0)
    assert app._still_frame(10.1)
    widget.still = False
    assert not app._still_frame(10.2)
    widget.still = True
    assert app._still_frame(10.3)

  def test_a_touch_is_drawn_and_so_is_the_frame_after_it(self):
    app = make_app(Still())
    assert not app._still_frame(10.0)
    assert app._still_frame(10.1)
    app._mouse_events = [object()]
    assert not app._still_frame(10.2)
    app._mouse_events = []
    assert not app._still_frame(10.3)  # the widget took the touch in after it had drawn
    assert app._still_frame(10.4)

  def test_another_widget_on_top_is_drawn_and_so_is_the_one_below_when_it_has_gone(self):
    home, dialog = Still(), Still()
    app = make_app(home)
    assert not app._still_frame(10.0)
    assert app._still_frame(10.1)
    app._nav_stack.append(dialog)
    assert not app._still_frame(10.2)
    app._nav_stack.pop()
    assert not app._still_frame(10.3)  # the dialog's picture is still up
    assert app._still_frame(10.4)

  def test_every_widget_on_screen_has_to_stand_still(self):
    below, above = Still(), Still(still=False)
    app = make_app(below, above)
    app._nav_stack_widgets_to_render = 2
    assert not app._still_frame(10.0)
    assert not app._still_frame(10.1)
    above.still = True
    assert app._still_frame(10.2)
    below.still = False
    assert not app._still_frame(10.3)

  def test_nothing_on_screen_is_no_still_picture(self):
    app = make_app()
    assert not app._still_frame(10.0)
    assert not app._still_frame(10.1)

  def test_a_frame_rate_counter_needs_every_frame(self):
    app = make_app(Still())
    app.set_show_frame_rate(True)
    assert not app._still_frame(10.0)
    assert not app._still_frame(10.1)
    app.set_show_frame_rate(False)
    app._show_fps = True
    assert not app._still_frame(10.2)
    app._show_fps = False
    app._show_touches = True
    assert not app._still_frame(10.3)

  def test_every_frame_is_drawn_where_each_one_is_wanted(self):
    app = make_app(Still())
    application.DRAW_EVERY_FRAME = True
    try:
      assert not app._still_frame(10.0)
      assert not app._still_frame(10.1)
    finally:
      application.DRAW_EVERY_FRAME = False

  def test_frame_rate_is_not_judged_right_after_a_wait(self):
    app = make_app(Still())
    now = time.monotonic()
    assert not app._frame_rate_settling()
    assert not app._still_frame(now)
    assert not app._frame_rate_settling()  # a drawn frame is no wait
    assert app._still_frame(now + 0.01)
    assert app._frame_rate_settling()
