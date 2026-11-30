#!/usr/bin/env python3
from itertools import chain
import os
from openpilot.common.basedir import BASEDIR
from openpilot.system.ui.lib.multilang import SYSTEM_UI_DIR, UI_DIR, TRANSLATIONS_DIR, multilang
from openpilot.selfdrive.ui.translations.potools import extract_strings, extract_alert_strings, extract_offroad_alert_strings, \
                                                         extract_message_tables, merge_entries, generate_pot, merge_po, init_po

LANGUAGES_FILE = os.path.join(str(TRANSLATIONS_DIR), "languages.json")
POT_FILE = os.path.join(str(TRANSLATIONS_DIR), "app.pot")

# Alerts are worded outside the UI, which translates their text when it shows them
ALERT_FILES = [
  "openpilot/selfdrive/selfdrived/events.py",
  "openpilot/sunnypilot/selfdrive/selfdrived/events.py",
  "openpilot/sunnypilot/selfdrive/selfdrived/events_base.py",
]
OFFROAD_ALERTS_FILE = "openpilot/selfdrive/selfdrived/alerts_offroad.json"
# So are the eSIM errors, which the eSIM screen of the settings shows
MESSAGE_TABLE_FILES = ["openpilot/common/esim/lpa.py"]


def update_translations():
  files = []
  for root, _, filenames in chain(os.walk(SYSTEM_UI_DIR),
                                  os.walk(os.path.join(str(UI_DIR), "widgets")),
                                  os.walk(os.path.join(str(UI_DIR), "layouts")),
                                  os.walk(os.path.join(str(UI_DIR), "onroad")),
                                  os.walk(os.path.join(str(UI_DIR), "sunnypilot")),
                                  os.walk(os.path.join(str(UI_DIR), "mici"))):
    for filename in filenames:
      if filename.endswith(".py"):
        files.append(os.path.relpath(os.path.join(root, filename), BASEDIR))

  # Extract translatable strings and generate .pot template
  entries = extract_strings(files, BASEDIR)
  merge_entries(entries, extract_alert_strings(ALERT_FILES, BASEDIR))
  merge_entries(entries, extract_offroad_alert_strings(OFFROAD_ALERTS_FILE, BASEDIR))
  merge_entries(entries, extract_message_tables(MESSAGE_TABLE_FILES, BASEDIR))
  generate_pot(entries, POT_FILE)

  # Generate/update translation files for each language
  for name in multilang.languages.values():
    po_file = os.path.join(str(TRANSLATIONS_DIR), f"app_{name}.po")
    if os.path.exists(po_file):
      merge_po(po_file, POT_FILE)
    else:
      init_po(POT_FILE, po_file, name)


if __name__ == "__main__":
  update_translations()
