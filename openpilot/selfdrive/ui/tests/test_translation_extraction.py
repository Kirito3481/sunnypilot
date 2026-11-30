import tempfile
from pathlib import Path

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.translations.potools import extract_alert_strings, extract_message_tables, extract_strings

UI_SOURCE = '''
a = tr("One piece")
b = tr("Split over " +
       "two lines " +
       "or three")
c = tr_noop("Marked " + "for later")
d = trn("{} file", "{} files " + "left", n)
e = tr(f"Made at run time {n}")
f = tr(variable)
g = tr("Mixed " + variable)
'''

ALERT_SOURCE = '''
def speed_alert(CP, metric) -> Alert:
  unit = "km/h" if metric else "mph"
  return NoEntryAlert(f"Drive above {speed} {unit} to engage")

def choice_alert(CP) -> Alert:
  text = "First choice"
  if CP.brand == "x":
    text = "Second choice"
  return NormalPermanentAlert("Fixed title", text)

def runtime_alert(sm) -> Alert:
  msg = ', '.join(names)
  return NoEntryAlert(msg, alert_text_1="Process Not Running")

class SoftDisableAlert(Alert):
  def __init__(self, alert_text_2: str, alert_text_1: str = "Default title"):
    super().__init__("TAKE CONTROL", alert_text_2, 1, 2)

EVENTS = {1: {"a": Alert("Static one", "Static two", 1, 2), "b": soft_disable_alert("From a factory")}}
'''

TABLE_SOURCE = '''
PLAIN_ERROR_MESSAGES = {1: "First message", 2: "Second message"}
TYPED_ERROR_MESSAGES: dict[tuple[str, str], str] = {("1", "2"): "Typed message " + "in two parts"}
ERROR_CODES = {1: "notAMessage"}
NOT_A_TABLE_MESSAGES = "Just a text"

def f():
  LOCAL_MESSAGES = {1: "Inside a function"}
'''


class TestExtraction(OpenpilotTestCase):
  def _extract(self, extractor, source: str) -> dict:
    with tempfile.TemporaryDirectory() as tmp:
      Path(tmp, "source.py").write_text(source, encoding="utf-8")
      return {entry.msgid: entry for entry in extractor(["source.py"], tmp)}

  def test_text_joined_with_plus_is_extracted_whole(self):
    entries = self._extract(extract_strings, UI_SOURCE)
    assert set(entries) == {"One piece", "Split over two lines or three", "Marked for later", "{} file"}
    assert entries["{} file"].msgid_plural == "{} files left"

  def test_message_tables(self):
    entries = self._extract(extract_message_tables, TABLE_SOURCE)
    assert set(entries) == {"First message", "Second message", "Typed message in two parts"}

  def test_alert_texts(self):
    entries = self._extract(extract_alert_strings, ALERT_SOURCE)
    assert set(entries) == {
      "Drive above {} km/h to engage", "Drive above {} mph to engage",
      "First choice", "Second choice", "Fixed title", "Process Not Running",
      "Default title", "TAKE CONTROL", "Static one", "Static two", "From a factory",
    }
