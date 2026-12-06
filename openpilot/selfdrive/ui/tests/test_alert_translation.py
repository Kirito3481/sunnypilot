from pathlib import Path

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.selfdrived.alertmanager import OFFROAD_ALERTS
from openpilot.selfdrive.selfdrived.events import EVENTS
from openpilot.selfdrive.ui.lib import alert_translation
from openpilot.selfdrive.ui.lib.alert_translation import tr_alert
from openpilot.selfdrive.ui.translations.potools import parse_po
from openpilot.sunnypilot.selfdrive.selfdrived.events import EVENTS_SP
from openpilot.sunnypilot.selfdrive.selfdrived.events_base import Alert
from openpilot.system.ui.lib.multilang import TRANSLATIONS_DIR, multilang

POT_FILE = Path(str(TRANSLATIONS_DIR)) / "app.pot"

TRANSLATIONS = {
  "Brake Hold Active": "브레이크 홀드 작동 중",
  "Drive above {} to engage": "{} 이상에서 켤 수 있습니다",
  "Following Distance: {}": "차간 거리: {}",
  "Standard": "표준",
  "Gas: {}%, Steer: {}%": "가속 {}%, 조향 {}%",
  "{}% full": "{}% 사용 중",
  "Steer Assist Unavailable Below {}": "{} {} 미만",  # asks for more values than the alert has
  "{}%": "{} 퍼센트",  # too little fixed text to be used as a template
}


def has_words(text: str) -> bool:
  return any(c.isalpha() for c in text)


class TestAlertTemplate(OpenpilotTestCase):
  """The alert texts the UI translates have to be in the translation template."""

  @classmethod
  def setUpClass(cls):
    super().setUpClass()
    _, entries = parse_po(POT_FILE)
    cls.msgids = {entry.msgid for entry in entries}

  def test_fixed_driving_alert_texts_are_in_template(self):
    missing = set()
    for events in (EVENTS, EVENTS_SP):
      for alerts in events.values():
        for alert in alerts.values():
          if isinstance(alert, Alert):
            missing.update(t for t in (alert.alert_text_1, alert.alert_text_2) if has_words(t) and t not in self.msgids)
    assert not missing, f"run update_translations.py, missing from app.pot: {sorted(missing)}"

  def test_offroad_alert_texts_are_in_template(self):
    missing = {a["text"] for a in OFFROAD_ALERTS.values() if has_words(a["text"]) and a["text"] not in self.msgids}
    assert not missing, f"run update_translations.py, missing from app.pot: {sorted(missing)}"


class TestTrAlert(OpenpilotTestCase):
  def setUp(self):
    self._saved = multilang._translations
    multilang._translations = dict(TRANSLATIONS)

  def tearDown(self):
    multilang._translations = self._saved

  def test_fixed_text(self):
    assert tr_alert("Brake Hold Active") == "브레이크 홀드 작동 중"

  def test_text_with_a_value(self):
    assert tr_alert("Drive above 30 km/h to engage") == "30 km/h 이상에서 켤 수 있습니다"

  def test_text_with_two_values(self):
    assert tr_alert("Gas: 12%, Steer: -5%") == "가속 12%, 조향 -5%"

  def test_value_with_its_own_translation(self):
    assert tr_alert("Following Distance: Standard") == "차간 거리: 표준"
    assert tr_alert("Following Distance: Relaxed") == "차간 거리: Relaxed"

  def test_unknown_text_is_unchanged(self):
    assert tr_alert("Something Else") == "Something Else"
    assert tr_alert("") == ""

  def test_translation_that_does_not_fit_is_ignored(self):
    assert tr_alert("Steer Assist Unavailable Below 20 km/h") == "Steer Assist Unavailable Below 20 km/h"

  def test_template_needs_fixed_text(self):
    assert tr_alert("45%") == "45%"
    assert tr_alert("45% full") == "45% 사용 중"

  def test_templates_follow_the_loaded_translations(self):
    assert tr_alert("Drive above 30 km/h to engage") == "30 km/h 이상에서 켤 수 있습니다"
    multilang._translations = {"Drive above {} to engage": "{} 넘으면 켜짐"}
    assert tr_alert("Drive above 30 km/h to engage") == "30 km/h 넘으면 켜짐"
    multilang._translations = {}
    assert tr_alert("Drive above 30 km/h to engage") == "Drive above 30 km/h to engage"
    assert alert_translation.MIN_TEMPLATE_TEXT > 0
