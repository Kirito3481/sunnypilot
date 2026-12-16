"""Translate alert texts that reach the UI already worded in English.

Driving alerts are worded by the process that raises them and arrive as finished text, so the UI
cannot wrap them in tr() where they are written. Instead the finished text is looked up here:

  - a fixed text ("Brake Hold Active") is looked up as it is
  - a text with values in it ("Drive above 20 km/h to engage") is matched against the templates
    in the translation file ("Drive above {} to engage") and its values are put into the
    translated template

Texts without a translation are returned unchanged.
"""
import re

from openpilot.system.ui.lib.multilang import multilang

_PLACEHOLDER = re.compile(r"\{[^{}]*\}")
# A template needs at least this much fixed text, so that a nearly empty one cannot match anything
MIN_TEMPLATE_TEXT = 4
MAX_REMEMBERED = 512


class _Templates:
  """The templates of the loaded translations, rebuilt when the translations change."""

  def __init__(self):
    self._source: dict[str, str] | None = None
    self._patterns: list[tuple[re.Pattern, str]] = []
    self._remembered: dict[str, str] = {}

  def _load(self, translations: dict[str, str]) -> None:
    self._source = translations
    self._remembered = {}
    found = []
    for msgid, msgstr in translations.items():
      parts = _PLACEHOLDER.split(msgid)
      fixed = sum(len(part.strip()) for part in parts)
      if len(parts) < 2 or fixed < MIN_TEMPLATE_TEXT:
        continue
      pattern = "(.*?)".join(re.escape(part.replace("{{", "{").replace("}}", "}")) for part in parts)
      found.append((fixed, re.compile(pattern, re.DOTALL), msgstr))
    # the template with the most fixed text is the most specific one, so it is tried first
    found.sort(key=lambda item: -item[0])
    self._patterns = [(pattern, msgstr) for _, pattern, msgstr in found]

  def translate(self, text: str, translations: dict[str, str]) -> str:
    if self._source is not translations:
      self._load(translations)

    if text in self._remembered:
      return self._remembered[text]

    result = text
    for pattern, msgstr in self._patterns:
      match = pattern.fullmatch(text)
      if match is None:
        continue
      # a value can be a word that has a translation of its own, e.g. the following distance
      values = [translations.get(value) or value for value in match.groups()]
      try:
        result = msgstr.format(*values)
      except (IndexError, KeyError, ValueError):
        result = text  # the translation asks for something the alert does not have
      break

    if len(self._remembered) < MAX_REMEMBERED:
      self._remembered[text] = result
    return result


_templates = _Templates()


def tr_alert(text: str) -> str:
  """Return the translation of an alert text, or the text itself when there is none."""
  translations = multilang._translations
  if not text or not translations:
    return text
  return translations.get(text) or _templates.translate(text, translations)
