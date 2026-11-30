import pyray as rl
from openpilot.system.ui.lib.application import FONT_SCALE, font_fallback, gui_app, split_emoji_runs

_cache: dict[int, rl.Vector2] = {}


def measure_text_cached(font: rl.Font, text: str, font_size: int, spacing: float = 0) -> rl.Vector2:
  """Caches text measurements to avoid redundant calculations."""
  font = font_fallback(font)
  spacing = round(spacing, 4)
  key = hash((font.texture.id, text, font_size, spacing))
  if key in _cache:
    return _cache[key]

  size = font_size * FONT_SCALE
  runs = split_emoji_runs(text)
  if runs is None:
    result = rl.measure_text_ex(font, text, size, spacing)  # noqa: TID251
  else:
    # same walk as the draw call: text and emoji pieces are measured with their own fonts
    width = spacing * (len(runs) - 1)
    height = 0.0
    for is_emoji, run in runs:
      run_font = (gui_app.emoji_font(run) if is_emoji else None) or font
      run_size = rl.measure_text_ex(run_font, run, size, spacing)  # noqa: TID251
      width += run_size.x
      height = max(height, run_size.y)
    result = rl.Vector2(width, height)

  _cache[key] = result
  return result
