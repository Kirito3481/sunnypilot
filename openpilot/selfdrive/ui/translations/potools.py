"""Pure Python tools for managing .po translation files.

Replaces GNU gettext CLI tools (xgettext, msginit, msgmerge) with Python
implementations for extracting, creating, and updating .po files.
"""

import ast
import json
import os
import re
from dataclasses import dataclass, field
from pathlib import Path


@dataclass
class POEntry:
  msgid: str = ""
  msgstr: str = ""
  msgid_plural: str = ""
  msgstr_plural: dict[int, str] = field(default_factory=dict)
  comments: list[str] = field(default_factory=list)
  source_refs: list[str] = field(default_factory=list)
  flags: list[str] = field(default_factory=list)

  @property
  def is_plural(self) -> bool:
    return bool(self.msgid_plural)


# ──── PO file parsing ────

def _parse_quoted(s: str) -> str:
  """Parse a PO-format quoted string, handling escape sequences."""
  s = s.strip()
  if not (s.startswith('"') and s.endswith('"')):
    raise ValueError(f"Expected quoted string: {s!r}")
  s = s[1:-1]
  result = []
  i = 0
  while i < len(s):
    if s[i] == '\\' and i + 1 < len(s):
      c = s[i + 1]
      if c == 'n':
        result.append('\n')
      elif c == 't':
        result.append('\t')
      elif c == '"':
        result.append('"')
      elif c == '\\':
        result.append('\\')
      else:
        result.append(s[i:i + 2])
      i += 2
    else:
      result.append(s[i])
      i += 1
  return ''.join(result)


def parse_po(path: str | Path) -> tuple[POEntry | None, list[POEntry]]:
  """Parse a .po/.pot file. Returns (header_entry, entries)."""
  with open(path, encoding='utf-8') as f:
    lines = f.readlines()

  entries: list[POEntry] = []
  header: POEntry | None = None
  cur: POEntry | None = None
  cur_field: str | None = None
  plural_idx = 0

  def finish(entry: POEntry | None):
    nonlocal header
    if entry is None:
      return
    if entry.msgid == "" and entry.msgstr:
      header = entry
    elif entry.msgid != "" or entry.is_plural:
      entries.append(entry)

  for raw in lines:
    line = raw.rstrip('\n')
    stripped = line.strip()

    if not stripped:
      finish(cur)
      cur = None
      cur_field = None
      continue

    # Skip obsolete entries
    if stripped.startswith('#~'):
      continue

    if stripped.startswith('#'):
      if cur is None:
        cur = POEntry()
      if stripped.startswith('#:'):
        cur.source_refs.append(stripped[2:].strip())
      elif stripped.startswith('#,'):
        cur.flags.extend(f.strip() for f in stripped[2:].split(',') if f.strip())
      else:
        cur.comments.append(line)
      continue

    if stripped.startswith('msgid_plural '):
      if cur is None:
        cur = POEntry()
      cur.msgid_plural = _parse_quoted(stripped[len('msgid_plural '):])
      cur_field = 'msgid_plural'
      continue

    if stripped.startswith('msgid '):
      if cur is None:
        cur = POEntry()
      cur.msgid = _parse_quoted(stripped[len('msgid '):])
      cur_field = 'msgid'
      continue

    m = re.match(r'msgstr\[(\d+)]\s+(.*)', stripped)
    if m:
      plural_idx = int(m.group(1))
      cur.msgstr_plural[plural_idx] = _parse_quoted(m.group(2))
      cur_field = 'msgstr_plural'
      continue

    if stripped.startswith('msgstr '):
      if cur is None:
        cur = POEntry()
      cur.msgstr = _parse_quoted(stripped[len('msgstr '):])
      cur_field = 'msgstr'
      continue

    if stripped.startswith('"'):
      val = _parse_quoted(stripped)
      if cur_field == 'msgid':
        cur.msgid += val
      elif cur_field == 'msgid_plural':
        cur.msgid_plural += val
      elif cur_field == 'msgstr':
        cur.msgstr += val
      elif cur_field == 'msgstr_plural':
        cur.msgstr_plural[plural_idx] += val

  finish(cur)
  return header, entries


# ──── PO file writing ────

def _quote(s: str) -> str:
  """Quote a string for .po file output."""
  s = s.replace('\\', '\\\\').replace('"', '\\"').replace('\t', '\\t')
  if '\n' in s and s != '\n':
    parts = s.split('\n')
    lines = ['""']
    for i, part in enumerate(parts):
      text = part + ('\\n' if i < len(parts) - 1 else '')
      if text:
        lines.append(f'"{text}"')
    return '\n'.join(lines)
  return f'"{s}"'.replace('\n', '\\n')


def write_po(path: str | Path, header: POEntry | None, entries: list[POEntry]) -> None:
  """Write a .po/.pot file."""
  with open(path, 'w', encoding='utf-8') as f:
    if header:
      for c in header.comments:
        f.write(c + '\n')
      f.write(f'msgid {_quote("")}\n')
      f.write(f'msgstr {_quote(header.msgstr)}\n\n')

    for entry in entries:
      for c in entry.comments:
        f.write(c + '\n')
      # Keep file-level context for translators, but drop line numbers to
      # avoid churning PO diffs on unrelated code edits.
      source_files = sorted({ref.rsplit(':', 1)[0] for ref in entry.source_refs})
      for ref in source_files:
        f.write(f'#: {ref}\n')
      # Runtime loading ignores gettext flags; omit them to reduce noise.
      f.write(f'msgid {_quote(entry.msgid)}\n')
      if entry.is_plural:
        f.write(f'msgid_plural {_quote(entry.msgid_plural)}\n')
        for idx in sorted(entry.msgstr_plural):
          f.write(f'msgstr[{idx}] {_quote(entry.msgstr_plural[idx])}\n')
      else:
        f.write(f'msgstr {_quote(entry.msgstr)}\n')
      f.write('\n')


# ──── String extraction (replaces xgettext) ────

def _literal_text(node: ast.AST) -> str | None:
  """The text of a string literal, including one written in pieces joined with "+".

  Long texts are often split over several lines that way. Returns None for anything whose text
  is not fixed in the source, such as a variable or an f-string.
  """
  if isinstance(node, ast.Constant):
    return node.value if isinstance(node.value, str) else None
  if isinstance(node, ast.BinOp) and isinstance(node.op, ast.Add):
    left, right = _literal_text(node.left), _literal_text(node.right)
    return left + right if left is not None and right is not None else None
  return None


def extract_strings(files: list[str], basedir: str) -> list[POEntry]:
  """Extract tr/trn/tr_noop calls from Python source files."""
  seen: dict[str, POEntry] = {}

  for filepath in files:
    full = os.path.join(basedir, filepath)
    with open(full, encoding='utf-8') as f:
      source = f.read()
    try:
      tree = ast.parse(source, filename=filepath)
    except SyntaxError:
      continue

    for node in ast.walk(tree):
      if not isinstance(node, ast.Call):
        continue

      func = node.func
      if isinstance(func, ast.Name):
        name = func.id
      elif isinstance(func, ast.Attribute):
        name = func.attr
      else:
        continue

      if name not in ('tr', 'trn', 'tr_noop'):
        continue

      ref = f'{filepath}:{node.lineno}'
      is_flagged = name in ('tr', 'trn')

      if name in ('tr', 'tr_noop'):
        msgid = _literal_text(node.args[0]) if node.args else None
        if msgid is None:
          continue
        if msgid in seen:
          if ref not in seen[msgid].source_refs:
            seen[msgid].source_refs.append(ref)
        else:
          flags = ['python-format'] if is_flagged else []
          seen[msgid] = POEntry(msgid=msgid, source_refs=[ref], flags=flags)

      elif name == 'trn':
        if len(node.args) < 2:
          continue
        msgid, msgid_plural = _literal_text(node.args[0]), _literal_text(node.args[1])
        if msgid is None or msgid_plural is None:
          continue
        if msgid in seen:
          if ref not in seen[msgid].source_refs:
            seen[msgid].source_refs.append(ref)
        else:
          flags = ['python-format'] if is_flagged else []
          seen[msgid] = POEntry(
            msgid=msgid, msgid_plural=msgid_plural,
            source_refs=[ref], flags=flags,
            msgstr_plural={0: '', 1: ''},
          )

  return list(seen.values())


# ──── Alert text extraction ────
#
# Alerts are not worded in the UI: driving alerts come from the modules that define the events,
# offroad alerts from a JSON file. The UI looks their English text up in the translations when it
# draws them, so the texts have to be in the template as well.

def _has_words(text: str) -> bool:
  return any(c.isalpha() for c in text)


def _text_variants(node: ast.AST, local_values: dict[str, list[ast.AST]], depth: int = 0) -> list[str]:
  """Every text an expression can produce. Parts only known at run time become "{}".

  Returns [] when the expression is not text that can be read from the source.
  """
  if isinstance(node, ast.Constant):
    return [node.value] if isinstance(node.value, str) else []

  if isinstance(node, ast.IfExp):
    body = _text_variants(node.body, local_values, depth)
    orelse = _text_variants(node.orelse, local_values, depth)
    return body + orelse if body and orelse else []

  if isinstance(node, ast.JoinedStr):
    variants = [""]
    for part in node.values:
      if isinstance(part, ast.Constant):
        choices = [str(part.value).replace("{", "{{").replace("}", "}}")]
      else:
        # a piece that is itself one of a few fixed words ("km/h" or "mph") gives one text per word
        choices = _text_variants(part.value, local_values, depth) if not part.format_spec else []
        choices = [c.replace("{", "{{").replace("}", "}}") for c in choices] or ["{}"]
      variants = [v + c for v in variants for c in choices]
    return variants

  if isinstance(node, ast.Name) and depth < 2:
    texts: list[str] = []
    for value in local_values.get(node.id, []):
      found = _text_variants(value, local_values, depth + 1)
      if not found:
        return []  # the name also gets a value that is only known at run time
      texts += found
    return texts

  return []


def _assigned_values(func: ast.AST) -> dict[str, list[ast.AST]]:
  """Map each local name of a function to the expressions assigned to it."""
  values: dict[str, list[ast.AST]] = {}
  for node in ast.walk(func):
    if isinstance(node, ast.Assign) and len(node.targets) == 1 and isinstance(node.targets[0], ast.Name):
      values.setdefault(node.targets[0].id, []).append(node.value)
    elif isinstance(node, ast.AnnAssign) and isinstance(node.target, ast.Name) and node.value is not None:
      values.setdefault(node.target.id, []).append(node.value)
  return values


def extract_alert_strings(files: list[str], basedir: str) -> list[POEntry]:
  """Extract the texts of driving alerts from the modules that define them.

  Collected are the text arguments of every call whose name ends in "alert" (Alert, NoEntryAlert,
  soft_disable_alert, ...) and the texts built into the alert classes themselves. An f-string
  becomes a template with "{}" for each value, e.g. "Drive above {} to engage".
  """
  seen: dict[str, POEntry] = {}

  def add(texts: list[str], ref: str) -> None:
    for text in texts:
      if not _has_words(text):
        continue
      if text in seen:
        if ref not in seen[text].source_refs:
          seen[text].source_refs.append(ref)
      else:
        seen[text] = POEntry(msgid=text, source_refs=[ref])

  def visit(node: ast.AST, local_values: dict[str, list[ast.AST]], in_alert_init: bool, filepath: str) -> None:
    for child in ast.iter_child_nodes(node):
      child_values, child_in_init = local_values, in_alert_init
      if isinstance(child, ast.ClassDef):
        child_in_init = False
        if child.name.endswith("Alert"):
          for item in child.body:
            if isinstance(item, ast.FunctionDef) and item.name == "__init__":
              ref = f'{filepath}:{item.lineno}'
              for default in item.args.defaults + [d for d in item.args.kw_defaults if d is not None]:
                add(_text_variants(default, {}), ref)
              visit(item, _assigned_values(item), True, filepath)
          continue
      elif isinstance(child, (ast.FunctionDef, ast.AsyncFunctionDef)):
        child_values, child_in_init = _assigned_values(child), False
      elif isinstance(child, ast.Call):
        func = child.func
        name = func.id if isinstance(func, ast.Name) else func.attr if isinstance(func, ast.Attribute) else ""
        if name.lower().endswith("alert") or in_alert_init:
          ref = f'{filepath}:{child.lineno}'
          for arg in child.args + [kw.value for kw in child.keywords]:
            add(_text_variants(arg, local_values), ref)
      elif in_alert_init and isinstance(child, ast.Assign):
        add(_text_variants(child.value, {}), f'{filepath}:{child.lineno}')
      visit(child, child_values, child_in_init, filepath)

  for filepath in files:
    with open(os.path.join(basedir, filepath), encoding='utf-8') as f:
      tree = ast.parse(f.read(), filename=filepath)
    visit(tree, {}, False, filepath)

  return list(seen.values())


def extract_offroad_alert_strings(filepath: str, basedir: str) -> list[POEntry]:
  """Extract the texts of the offroad alerts ("%1" stands for a value filled in when shown)."""
  with open(os.path.join(basedir, filepath), encoding='utf-8') as f:
    alerts = json.load(f)

  seen: dict[str, POEntry] = {}
  for alert in alerts.values():
    text = alert.get("text", "")
    if _has_words(text) and text not in seen:
      seen[text] = POEntry(msgid=text, source_refs=[f'{filepath}:1'])
  return list(seen.values())


def extract_message_tables(files: list[str], basedir: str, suffix: str = "_MESSAGES") -> list[POEntry]:
  """Extract the texts of message tables: module-level dicts whose name ends in the suffix.

  Like alerts, some errors are worded outside the UI (eSIM errors, where the eUICC is talked to)
  and the UI looks their text up in the translations when it shows them.
  """
  seen: dict[str, POEntry] = {}
  for filepath in files:
    with open(os.path.join(basedir, filepath), encoding='utf-8') as f:
      tree = ast.parse(f.read(), filename=filepath)

    for node in tree.body:
      if isinstance(node, ast.Assign) and len(node.targets) == 1:
        target, value = node.targets[0], node.value
      elif isinstance(node, ast.AnnAssign):
        target, value = node.target, node.value
      else:
        continue
      if not (isinstance(target, ast.Name) and target.id.endswith(suffix) and isinstance(value, ast.Dict)):
        continue

      for item in value.values:
        text = _literal_text(item)
        if text and _has_words(text) and text not in seen:
          seen[text] = POEntry(msgid=text, source_refs=[f'{filepath}:{item.lineno}'])
  return list(seen.values())


def merge_entries(entries: list[POEntry], extra: list[POEntry]) -> list[POEntry]:
  """Add entries to a list, joining the source references of texts that are already in it."""
  by_msgid = {e.msgid: e for e in entries}
  for entry in extra:
    if entry.msgid in by_msgid:
      refs = by_msgid[entry.msgid].source_refs
      refs.extend(ref for ref in entry.source_refs if ref not in refs)
    else:
      by_msgid[entry.msgid] = entry
      entries.append(entry)
  return entries


# ──── POT generation ────

def _build_pot_header() -> POEntry:
  return POEntry(
    msgstr='Content-Type: text/plain; charset=UTF-8\n',
  )


def _build_po_header(language: str) -> POEntry:
  plural_forms = PLURAL_FORMS.get(language, 'nplurals=2; plural=(n != 1);')
  return POEntry(
    msgstr='Content-Type: text/plain; charset=UTF-8\n' +
      f'Language: {language}\n' +
      f'Plural-Forms: {plural_forms}\n',
  )


def generate_pot(entries: list[POEntry], pot_path: str | Path) -> None:
  """Generate a .pot template file from extracted entries."""
  write_po(pot_path, _build_pot_header(), entries)


# ──── PO init (replaces msginit) ────

PLURAL_FORMS: dict[str, str] = {
  'en': 'nplurals=2; plural=(n != 1);',
  'de': 'nplurals=2; plural=(n != 1);',
  'fr': 'nplurals=2; plural=(n > 1);',
  'es': 'nplurals=2; plural=(n != 1);',
  'pt-BR': 'nplurals=2; plural=(n > 1);',
  'tr': 'nplurals=2; plural=(n != 1);',
  'uk': 'nplurals=3; plural=(n%10==1 && n%100!=11 ? 0 : n%10>=2 && n%10<=4 && (n%100<12 || n%100>14) ? 1 : 2);',
  'th': 'nplurals=1; plural=0;',
  'zh-CHT': 'nplurals=1; plural=0;',
  'zh-CHS': 'nplurals=1; plural=0;',
  'ko': 'nplurals=1; plural=0;',
  'ja': 'nplurals=1; plural=0;',
}


def init_po(pot_path: str | Path, po_path: str | Path, language: str) -> None:
  """Create a new .po file from a .pot template (replaces msginit)."""
  _, entries = parse_po(pot_path)
  plural_forms = PLURAL_FORMS.get(language, 'nplurals=2; plural=(n != 1);')

  nplurals = int(re.search(r'nplurals=(\d+)', plural_forms).group(1))
  for e in entries:
    if e.is_plural:
      e.msgstr_plural = dict.fromkeys(range(nplurals), '')

  write_po(po_path, _build_po_header(language), entries)


# ──── PO merge (replaces msgmerge) ────

def merge_po(po_path: str | Path, pot_path: str | Path) -> None:
  """Update a .po file with entries from a .pot template (replaces msgmerge --update)."""
  _, po_entries = parse_po(po_path)
  _, pot_entries = parse_po(pot_path)
  language = Path(po_path).stem.removeprefix("app_")

  existing = {e.msgid: e for e in po_entries}
  merged = []

  for pot_e in pot_entries:
    if pot_e.msgid in existing:
      old = existing[pot_e.msgid]
      old.source_refs = pot_e.source_refs
      old.flags = pot_e.flags
      old.comments = pot_e.comments
      if pot_e.is_plural:
        old.msgid_plural = pot_e.msgid_plural
      merged.append(old)
    else:
      merged.append(pot_e)

  merged.sort(key=lambda e: e.msgid)
  write_po(po_path, _build_po_header(language), merged)
