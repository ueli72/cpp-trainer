#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""C++ Trainer — Lern-App (PyQt6).

GUI-Hülle für das trainer-Skript: Aufgabenbaum, Editor, Kompilieren/
Testen/Starten, Konsole, Aufgaben-Spalte, Cheatsheet-Fenster und ein
interaktiver OpenCode-Agent. Alle Aktionen laufen über ./trainer.
"""

import glob
import html
import json
import os
import re
import shlex
import subprocess
import sys
import shutil
import traceback

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LEKTIONEN_DIR = os.path.join(ROOT, "lektionen")
TRAINER = os.path.join(ROOT, "trainer")
PROGRESS_FILE = os.path.join(ROOT, "fortschritt.json")

# opencode auch ohne Shell-Profil finden (z. B. bei Start per Desktop-Icon):
# ~/.opencode/bin vor den PATH stellen.
_opencode_bin = os.path.join(os.path.expanduser("~"), ".opencode", "bin")
if os.path.isdir(_opencode_bin):
    os.environ["PATH"] = _opencode_bin + os.pathsep + os.environ.get("PATH", "")
OPENCODE = shutil.which("opencode") or "opencode"

# ---------------------------------------------------------------- Markdown

try:
    import markdown

    _MD_EXT = ["fenced_code", "tables"]
    _MD_CFG_BASIS = {}
    try:
        import pygments  # noqa: F401
        _MD_EXT.append("codehilite")
        _MD_CFG_BASIS = {"guess_lang": False}
    except ImportError:
        pass

    def _md_cfg(mit_nl2br=False):
        cfg = dict(_MD_CFG_BASIS)
        if "codehilite" in _MD_EXT:
            cfg["codehilite"] = {"noclasses": True,
                                 "pygments_style": SCHEME["pygments"],
                                 "guess_lang": False}
        ext = _MD_EXT + ["nl2br"] if mit_nl2br else _MD_EXT
        return ext, cfg

    def md_html(text):
        """Klassisches Markdown (Aufgabe/Cheatsheet): Absätze über Leerzeilen."""
        ext, cfg = _md_cfg()
        return markdown.markdown(text, extensions=ext, extension_configs=cfg)

    def md_chat_html(text):
        """Chat-Variante: einzelne Zeilenumbrüche bleiben sichtbar (nl2br)."""
        ext, cfg = _md_cfg(mit_nl2br=True)
        return markdown.markdown(text, extensions=ext, extension_configs=cfg)
except ImportError:
    def md_html(text):
        return "<pre style=\"font-family:monospace\">" + html.escape(text) + "</pre>"

    def md_chat_html(text):
        return md_html(text)


def fail(msg):
    print(msg, file=sys.stderr)
    sys.exit(1)


try:
    from PyQt6.QtCore import (QEvent, QPoint, QRect, QSize, Qt, QTimer,
                              QProcess, QRegularExpression, QSettings)
    from PyQt6.QtGui import (QBrush, QColor, QFont, QGuiApplication, QIcon,
                             QKeySequence, QPainter, QPalette, QShortcut,
                             QSyntaxHighlighter, QTextCharFormat)
    from PyQt6.QtWidgets import (QApplication, QRadioButton, QGroupBox,
                                 QMessageBox,
                                 QComboBox,
                                 QDialog, QHBoxLayout,
                                 QInputDialog, QLabel, QLineEdit, QMainWindow,
                                 QPlainTextEdit,
                                 QPushButton, QSpinBox, QSplitter, QTabWidget,
                                 QTextBrowser, QTreeWidget, QTreeWidgetItem,
                                 QVBoxLayout, QWidget, QTextEdit)
except ImportError:
    fail("PyQt6 ist nicht installiert.\n"
         "Bitte die App über ./start.sh starten (richtet alles ein).")


ANSI_RE = re.compile(r"\x1b\[[0-9;]*[A-Za-z]|\x1b\][^\x07]*(?:\x07|\x1b\\)")


def _gui_excepthook(etype, value, tb):
    """Fehler in Qt-Slots loggen, statt die App abzustürzen."""
    traceback.print_exception(etype, value, tb)


sys.excepthook = _gui_excepthook


# Farben ans System-Theme angepasst (hell/dunkel) — in main() gesetzt.
SCHEME = {
    "text": "#333333", "agent_text": "#0f4c5c", "user": "#1a4d8f",
    "system": "#666666", "header": "#666666", "error": "#c62828",
    "warn": "#b26a00", "success": "#2e7d32", "pygments": "friendly",
    "hl_keyword": "#0033b3", "hl_type": "#7d3fa3", "hl_string": "#a31515",
    "hl_number": "#098658", "hl_comment": "#6a9955", "hl_preproc": "#7d5d00",
    "zeilen_hg": "#eef1f4", "zeilen_text": "#8a97a5", "zeile_aktiv": "#eef3fb",
}


_THEME_VORGABE = {"stil": None, "palette": None}


def _dunkle_palette():
    p = QPalette()
    fenster = QColor(45, 45, 48)
    text = QColor(232, 234, 237)
    basis = QColor(30, 30, 33)
    p.setColor(QPalette.ColorRole.Window, fenster)
    p.setColor(QPalette.ColorRole.WindowText, text)
    p.setColor(QPalette.ColorRole.Base, basis)
    p.setColor(QPalette.ColorRole.AlternateBase, QColor(37, 37, 40))
    p.setColor(QPalette.ColorRole.ToolTipBase, basis)
    p.setColor(QPalette.ColorRole.ToolTipText, text)
    p.setColor(QPalette.ColorRole.Text, text)
    p.setColor(QPalette.ColorRole.Button, fenster)
    p.setColor(QPalette.ColorRole.ButtonText, text)
    p.setColor(QPalette.ColorRole.Highlight, QColor(38, 108, 138))
    p.setColor(QPalette.ColorRole.HighlightedText, text)
    p.setColor(QPalette.ColorRole.PlaceholderText, QColor(130, 130, 134))
    return p


def theme_anwenden(app, modus):
    """Hell/Dunkel erzwingen (Fusion) oder den Originalstil wiederherstellen."""
    app.setStyle("Fusion")
    if modus == "dunkel":
        app.setPalette(_dunkle_palette())
    elif modus == "hell":
        app.setPalette(QPalette())
    else:
        if _THEME_VORGABE["stil"]:
            app.setStyle(_THEME_VORGABE["stil"])
        app.setPalette(_THEME_VORGABE["palette"] or QPalette())


def farbschema():
    app = QApplication.instance()
    if app is None:
        return SCHEME
    hell = app.palette().color(QPalette.ColorRole.Window).lightness() > 127
    if hell:
        SCHEME.update({
            "text": "#333333", "agent_text": "#0f4c5c", "user": "#1a4d8f",
            "system": "#666666", "header": "#666666", "error": "#c62828",
            "warn": "#b26a00", "success": "#2e7d32", "pygments": "friendly",
            "hl_keyword": "#0033b3", "hl_type": "#7d3fa3",
            "hl_string": "#a31515", "hl_number": "#098658",
            "hl_comment": "#6a9955", "hl_preproc": "#7d5d00",
            "zeilen_hg": "#eef1f4", "zeilen_text": "#8a97a5",
            "zeile_aktiv": "#eef3fb",
        })
    else:
        SCHEME.update({
            "text": "#e8eaed", "agent_text": "#c9e3f5", "user": "#8ab4f8",
            "system": "#9aa0a6", "header": "#9aa0a6", "error": "#ff8a80",
            "warn": "#ffb74d", "success": "#81c784", "pygments": "monokai",
            "hl_keyword": "#569cd6", "hl_type": "#4ec9b0",
            "hl_string": "#ce9178", "hl_number": "#b5cea8",
            "hl_comment": "#6a9955", "hl_preproc": "#c586c0",
            "zeilen_hg": "#22262d", "zeilen_text": "#6e7681",
            "zeile_aktiv": "#2b333d",
        })
    return SCHEME



def strip_ansi(text):
    """Farb-/Steuer-Codes aus Terminal-Ausgaben entfernen."""
    return ANSI_RE.sub("", text)


def auth_json_path():
    data_dir = os.environ.get("XDG_DATA_HOME",
                              os.path.expanduser("~/.local/share"))
    return os.path.join(data_dir, "opencode", "auth.json")


def saved_providers():
    """Anbieter mit gespeichertem API-Key (aus opencode auth login)."""
    try:
        with open(auth_json_path(), encoding="utf-8") as f:
            data = json.load(f)
        return {k for k, v in data.items()
                if isinstance(v, dict) and v.get("key")}
    except (OSError, ValueError):
        return set()


def monospace(size=10):
    f = QFont("Monospace")
    f.setStyleHint(QFont.StyleHint.TypeWriter)
    f.setFixedPitch(True)
    f.setPointSize(size)
    return f


def lesson_title(lesson_dir):
    """Titel aus der ersten README-Zeile, sonst Ordnername."""
    readme = os.path.join(lesson_dir, "README.md")
    try:
        with open(readme, encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if line.startswith("# "):
                    return line[2:].strip()
    except OSError:
        pass
    return os.path.basename(lesson_dir)


def _neue_datei_pruefen(name):
    """Dateinamen für „Neue Datei" prüfen. Liefert (ok, fehlergrund)."""
    name = (name or "").strip()
    if not name:
        return False, "Bitte einen Dateinamen eingeben."
    if os.path.basename(name) != name or name in (".", ".."):
        return False, "Nur ein Dateiname ohne Pfad — z. B. helfer.h"
    if not name.endswith((".cpp", ".h", ".hpp")):
        return False, ("Nur .cpp / .h / .hpp anlegen — sonst zeigt die "
                       "Reiterleiste die Datei nicht, bzw. der Trainer "
                       "kompiliert sie nicht.")
    return True, ""


def console_color(line):
    if "error:" in line or "FEHLGESCHLAGEN" in line or "✘" in line:
        return SCHEME["error"]
    if "warning:" in line:
        return SCHEME["warn"]
    if "✔" in line or "BESTANDEN" in line:
        return SCHEME["success"]
    return None


# --------------------------------------------------------- Syntax-Highlight

class CppHighlighter(QSyntaxHighlighter):
    KEYWORDS = (
        "if|else|for|while|do|return|break|continue|switch|case|default|"
        "new|delete|this|nullptr|true|false|operator"
    )
    TYPES = (
        "void|int|char|bool|float|double|long|short|unsigned|signed|auto|"
        "size_t|struct|class|enum|union|public|private|protected|const|"
        "constexpr|static|namespace|using|template|typename|typedef"
    )

    def __init__(self, document):
        super().__init__(document)
        def fmt(color, bold=False, italic=False):
            f = QTextCharFormat()
            f.setForeground(QColor(color))
            if bold:
                f.setFontWeight(QFont.Weight.Bold)
            if italic:
                f.setFontItalic(True)
            return f

        self.rules = [
            (QRegularExpression(r"^\s*#[^\n]*"), fmt(SCHEME["hl_preproc"])),
            (QRegularExpression(r"\b(?:%s)\b" % self.KEYWORDS),
             fmt(SCHEME["hl_keyword"], bold=True)),
            (QRegularExpression(r"\b(?:%s)\b" % self.TYPES), fmt(SCHEME["hl_type"])),
            (QRegularExpression(r'"(?:[^"\\]|\\.)*"'), fmt(SCHEME["hl_string"])),
            (QRegularExpression(r"'(?:[^'\\]|\\.)*'"), fmt(SCHEME["hl_string"])),
            (QRegularExpression(r"\b\d+(?:\.\d+)?f?\b"), fmt(SCHEME["hl_number"])),
            (QRegularExpression(r"//[^\n]*"), fmt(SCHEME["hl_comment"], italic=True)),
        ]
        self.comment_fmt = fmt(SCHEME["hl_comment"], italic=True)
        self.re_start = QRegularExpression(r"/\*")
        self.re_end = QRegularExpression(r"\*/")

    def highlightBlock(self, text):
        for pattern, fmt in self.rules:
            m = pattern.globalMatch(text)
            while m.hasNext():
                mm = m.next()
                self.setFormat(mm.capturedStart(), mm.capturedLength(), fmt)
        # mehrzeilige /* … */-Kommentare
        self.setCurrentBlockState(0)
        if self.previousBlockState() != 1:
            m = self.re_start.match(text)
            start = m.capturedStart() if m.hasMatch() else -1
        else:
            start = 0
        while start >= 0:
            m = self.re_end.match(text, start)
            if m.hasMatch():
                end = m.capturedEnd()
                self.setFormat(start, end - start, self.comment_fmt)
                nm = self.re_start.match(text, end)
                start = nm.capturedStart() if nm.hasMatch() else -1
            else:
                self.setFormat(start, len(text) - start, self.comment_fmt)
                self.setCurrentBlockState(1)
                start = -1


# ------------------------------------------------------------- Editor

class ZeilenNummernLeiste(QWidget):
    """Zeilennummern links neben dem Editor (Muster: Qt Code Editor Example)."""

    def __init__(self, editor):
        super().__init__(editor)
        self.editor = editor

    def _breite(self):
        ziffern = max(2, len(str(max(1, self.editor.blockCount()))))
        return 14 + self.editor.fontMetrics().horizontalAdvance("9") * ziffern

    def sizeHint(self):
        return QSize(self._breite(), 0)

    def aktualisiere_breite(self, *_):
        if self._breite() != self.width():
            self.setFixedWidth(self._breite())

    def paintEvent(self, event):
        maler = QPainter(self)
        # Wichtig: derselbe Font wie im Editor — sonst sind die Nummern
        # anders groß und verschieben sich vertikal gegenüber dem Code.
        maler.setFont(self.editor.font())
        maler.fillRect(event.rect(), QColor(SCHEME["zeilen_hg"]))
        block = self.editor.firstVisibleBlock()
        nummer = block.blockNumber()
        oben = round(self.editor.blockBoundingGeometry(block).translated(
            self.editor.contentOffset()).top())
        while block.isValid() and oben <= event.rect().bottom():
            if block.isVisible():
                maler.setPen(QColor(SCHEME["zeilen_text"]))
                maler.drawText(0, oben, self.width() - 8,
                               self.editor.fontMetrics().height(),
                               Qt.AlignmentFlag.AlignRight, str(nummer + 1))
            block = block.next()
            oben = round(self.editor.blockBoundingGeometry(block).translated(
                self.editor.contentOffset()).top())
            nummer += 1
        maler.end()


class CodeEditor(QPlainTextEdit):
    """Editor mit Zeilennummern, Markierung der aktuellen Zeile und
    Auto-Einrückung (Enter erbt die Einrückung, { gibt eine Stufe extra)."""

    def __init__(self, parent=None):
        super().__init__(parent)
        self.leiste = ZeilenNummernLeiste(self)
        self.blockCountChanged.connect(self._leistenbreite_aktualisieren)
        self.updateRequest.connect(self._leisten_aktualisieren)
        self.cursorPositionChanged.connect(self._aktuelle_zeile)
        self._leistenbreite_aktualisieren()

    def _leistenbreite_aktualisieren(self, *_):
        self.leiste.setFixedWidth(self.leiste._breite())

    def _leisten_aktualisieren(self, rect, dy):
        if dy:
            self.leiste.scroll(0, dy)
        else:
            self.leiste.update(0, rect.y(), self.leiste.width(), rect.height())
        if self.leiste._breite() != self.leiste.width():
            self.leiste.setFixedWidth(self.leiste._breite())

    def resizeEvent(self, event):
        super().resizeEvent(event)
        cr = self.contentsRect()
        self.leiste.setGeometry(
            QRect(cr.left(), cr.top(), self.leiste._breite(), cr.height()))
        # QTextEdit/QPlainTextEdit setzt die Viewport-Ränder bei jedem
        # resizeEvent selbst zurück — deshalb hier erneut anwenden:
        self.setViewportMargins(self.leiste._breite(), 0, 0, 0)

    def _aktuelle_zeile(self):
        auswahl = QTextEdit.ExtraSelection()
        auswahl.format.setBackground(QColor(SCHEME["zeile_aktiv"]))
        auswahl.format.setProperty(
            QTextCharFormat.Property.FullWidthSelection, True)
        auswahl.cursor = self.textCursor()
        self.setExtraSelections([auswahl])

    def keyPressEvent(self, event):
        if event.key() in (Qt.Key.Key_Return, Qt.Key.Key_Enter):
            cursor = self.textCursor()
            zeile = cursor.block().text()
            einrueck = re.match(r"[ \t]*", zeile).group(0)
            extra = "    " if zeile.rstrip().endswith("{") else ""
            cursor.insertText("\n" + einrueck + extra)
            self.ensureCursorVisible()
            return
        super().keyPressEvent(event)


# ------------------------------------------------------------- Konsole

class Console(QPlainTextEdit):
    """Zeilenweise gepufferte, gefärbte Ausgabe."""

    def __init__(self):
        super().__init__()
        self.setReadOnly(True)
        self.setFont(monospace())
        self.setMaximumBlockCount(5000)
        self._buf = ""

    def clear_output(self):
        self.clear()
        self._buf = ""

    def write(self, text):
        self._buf += text
        while "\n" in self._buf:
            line, self._buf = self._buf.split("\n", 1)
            self._line(line)

    def write_line(self, text, color=None):
        """Sofortige eigene Zeile (z. B. für Überschriften)."""
        self._buf = ""
        self._line(text, color)

    def flush(self):
        if self._buf:
            self._line(self._buf)
            self._buf = ""

    def _line(self, line, color=None):
        color = color or console_color(line)
        esc = html.escape(line) if line else " "
        if color:
            self.appendHtml(f'<span style="color:{color}">{esc}</span>')
        else:
            self.appendPlainText(line)
        self.verticalScrollBar().setValue(self.verticalScrollBar().maximum())


# ------------------------------------------------------------- Chat-Ansicht

class Chat(QTextBrowser):
    """Chat-Ansicht: Einträge als Liste; die Agent-Antwort wird während
    des Laufens live gezeigt und am Ende als Markdown (mit Code-Highlighting)
    gerendert — ohne "Agent:"-Präfix pro Zeile."""

    def __init__(self):
        super().__init__()
        self.setFont(monospace())
        self.setOpenExternalLinks(False)
        self._entries = []

    def clear_chat(self):
        self._entries = [("system", "Verlauf gelöscht.")]
        self._render()

    def add_system(self, text):
        self._entries.append(("system", text))
        self._render()

    def add_error(self, text):
        self._entries.append(("error", text))
        self._render()

    def add_user(self, text):
        self._entries.append(("user", text))
        self._render()

    def begin_agent(self):
        self._entries.append(("agent_live", ""))
        self._render()

    def update_agent(self, text):
        for i in range(len(self._entries) - 1, -1, -1):
            if self._entries[i][0] in ("agent_live", "agent"):
                self._entries[i] = ("agent_live", text)
                break
        self._render()

    def finish_agent(self, text):
        for i in range(len(self._entries) - 1, -1, -1):
            if self._entries[i][0] in ("agent_live", "agent"):
                self._entries[i] = ("agent", text)
                break
        self._render()

    def _render(self):
        parts = []
        for kind, text in self._entries:
            if kind == "user":
                esc = html.escape(text).replace("\n", "<br>")
                parts.append(f'<div style="color:{SCHEME["user"]};'
                             f'margin:10px 0 2px 0"><b>Du:</b> {esc}</div>')
            elif kind == "agent_live":
                parts.append(f'<div style="color:{SCHEME["agent_text"]};'
                             f'margin:6px 0;white-space:pre-wrap">'
                             f'{html.escape(text)}</div>')
            elif kind == "agent":
                parts.append(f'<div style="color:{SCHEME["header"]};'
                             f'margin:10px 0 2px 0">🤖 Agent</div>')
                parts.append(f'<div style="color:{SCHEME["agent_text"]};'
                             f'margin:0 0 14px 0">{md_chat_html(text)}</div>')
            elif kind == "system":
                parts.append(f'<div style="color:{SCHEME["system"]};margin:2px 0">'
                             f'{html.escape(text)}</div>')
            elif kind == "error":
                parts.append(f'<div style="color:{SCHEME["error"]};margin:2px 0">'
                             f'{html.escape(text)}</div>')
        self.setHtml("".join(parts))
        sb = self.verticalScrollBar()
        sb.setValue(sb.maximum())


# ------------------------------------------------------------- Konfiguration

class ConfigDialog(QDialog):
    """Zeigt den Agent-Status und wählt das Modell.

    API-Keys/Anbieter konfiguriert man mit opencode-Bordmitteln
    (`opencode auth login`) — die App nutzt sie automatisch.
    """

    def __init__(self, parent, settings, current_model):
        super().__init__(parent)
        self.hauptfenster = parent
        self.setWindowTitle("Agent-Konfiguration")
        self.settings = settings
        self.resize(640, 470)
        self.result_model = current_model

        v = QVBoxLayout(self)

        v.addWidget(QLabel("OpenCode-Version:"))
        self.version_label = QLabel("wird gelesen …")
        v.addWidget(self.version_label)

        v.addWidget(QLabel("Anbieter mit gespeichertem API-Key:"))
        providers = sorted(saved_providers())
        self.provider_label = QLabel(", ".join(providers) if providers
                                     else "keine — siehe Hinweis unten")
        v.addWidget(self.provider_label)

        v.addWidget(QLabel("Modell für den Agent-Tab (anbieter/modell):"))
        self.model = QComboBox()
        self.model.setEditable(True)
        self.model.setCurrentText(current_model)
        v.addWidget(self.model)
        self.models_status = QLabel("Modelle werden geladen …")
        v.addWidget(self.models_status)

        v.addWidget(QLabel("Pre-Prompt — Vorgabe für jede Agent-Antwort:"))
        self.preprompt_edit = QPlainTextEdit()
        self.preprompt_edit.setPlaceholderText(
            "z. B. „Halte dich sehr kurz.“ oder „Antworte auf Deutsch und "
            "nur mit Hinweisen.“")
        self.preprompt_edit.setPlainText(self.settings.value("preprompt", ""))
        self.preprompt_edit.setFixedHeight(
            int(3.4 * self.preprompt_edit.fontMetrics().height()))
        v.addWidget(self.preprompt_edit)

        self.status = QLabel("")
        self.status.setWordWrap(True)
        v.addWidget(self.status)

        self._test_proc = None
        self._test_cancelled = False
        self._test_seconds = 0
        self._test_timer = QTimer(self)
        self._test_timer.setInterval(1000)
        self._test_timer.timeout.connect(self._test_tick)

        row = QHBoxLayout()
        self.b_test = QPushButton("Verbindung testen")
        self.b_test.clicked.connect(self.test_connection)
        b_save = QPushButton("Übernehmen")
        b_save.clicked.connect(self.accept)
        b_cancel = QPushButton("Abbrechen")
        b_cancel.clicked.connect(self.reject)
        row.addWidget(self.b_test)
        row.addStretch(1)
        row.addWidget(b_save)
        row.addWidget(b_cancel)
        v.addLayout(row)

        hint = QLabel(
            "Hinweis: API-Keys und Anbieter konfigurierst du im Terminal mit\n"
            "`opencode auth login` — die App nutzt automatisch die dort\n"
            "gespeicherten Schlüssel. Modell-Liste kommt von `opencode models`.")
        hint.setWordWrap(True)
        hint.setStyleSheet("")
        v.addWidget(hint)

        self.fetch_models()
        self.fetch_version()

    def fetch_models(self):
        self._models_proc = QProcess(self)
        self._models_proc.setWorkingDirectory(ROOT)
        self._models_proc.finished.connect(self._models_done)
        self._models_proc.errorOccurred.connect(self._models_error)
        self._models_proc.start(OPENCODE, ["models"])
        QTimer.singleShot(60000, self._models_timeout)

    def _models_free(self):
        """Prozess freigeben — True, wenn dieser Handler zuständig war."""
        proc = getattr(self, "_models_proc", None)
        if proc is None:
            return False
        proc.kill()
        self._models_proc = None
        return True

    def _models_timeout(self):
        if self._models_free():
            self.models_status.setText(
                "Timeout — läuft `opencode models` im Projektordner im Terminal? "
                "(Beim ersten Start lädt opencode die Modell-Liste aus dem Netz.)")

    def _models_error(self, err):
        if err != QProcess.ProcessError.FailedToStart:
            return   # Absturz/Timeout behandelt _models_done
        if self._models_free():
            self.models_status.setText(
                "opencode konnte nicht gestartet werden — "
                "./install.sh ausführen oder `opencode` einmal im Terminal starten.")

    def _models_done(self, code, _status):
        proc = self._models_proc
        self._models_proc = None
        if proc is None:
            return
        if code != 0:
            self.models_status.setText("`opencode models` fehlgeschlagen — "
                                       "Modell bitte von Hand eintippen.")
            return
        data = bytes(proc.readAllStandardOutput()).decode("utf-8", "replace")
        models = sorted(line.strip() for line in data.splitlines()
                        if "/" in line.strip())
        current = self.model.currentText()
        self.model.clear()
        self.model.addItems(models)
        self.model.setCurrentText(current)
        self.models_status.setText(f"{len(models)} Modelle gefunden.")

    def fetch_version(self):
        self._version_proc = QProcess(self)
        self._version_proc.finished.connect(self._version_done)
        self._version_proc.errorOccurred.connect(self._version_error)
        self._version_proc.start(OPENCODE, ["--version"])
        QTimer.singleShot(15000, self._version_timeout)

    def _version_free(self):
        proc = getattr(self, "_version_proc", None)
        if proc is None:
            return False
        proc.kill()
        self._version_proc = None
        return True

    def _version_timeout(self):
        if self._version_free():
            self.version_label.setText("Timeout — läuft `opencode --version` im Terminal?")

    def _version_error(self, err):
        if err != QProcess.ProcessError.FailedToStart:
            return
        if self._version_free():
            self.version_label.setText("opencode nicht gefunden — ./install.sh ausführen.")

    def _version_done(self, code, _status):
        proc = self._version_proc
        self._version_proc = None
        if proc is None:
            return
        data = bytes(proc.readAllStandardOutput()).decode("utf-8", "replace").strip()
        self.version_label.setText(data if data else "opencode nicht gefunden!")

    def test_connection(self):
        if self._test_proc is not None:      # läuft schon → abbrechen
            self._test_cancelled = True
            self._test_proc.kill()
            return
        model = self.model.currentText().strip()
        if not model:
            self.status.setText("erst ein Modell wählen.")
            return
        self._test_cancelled = False
        self._test_seconds = 0
        self.status.setText("Test läuft … (Denk-Modelle können länger brauchen)")
        self.b_test.setText("Abbrechen")
        self._test_proc = QProcess(self)
        self._test_proc.setWorkingDirectory(ROOT)
        self._test_proc.finished.connect(self._test_done)
        self._test_proc.errorOccurred.connect(self._test_error)
        self._test_proc.start(OPENCODE, ["run", "--standalone", "-m", model,
                                           "-s", "ses_trainer_config_test",
                                           "--auto", "Antworte mit genau: OK"])
        self._test_proc.closeWriteChannel()   # stdin schließen — sonst wartet opencode
        self._test_timer.start()

    def _test_error(self, err):
        if err != QProcess.ProcessError.FailedToStart:
            return
        self._test_timer.stop()
        self.b_test.setText("Verbindung testen")
        self.status.setText("opencode konnte nicht gestartet werden - "
                            "./install.sh ausfuehren.")
        self._test_proc = None

    def _test_tick(self):
        self._test_seconds += 1
        self.status.setText(f"Test läuft … {self._test_seconds} s "
                            "(Denk-Modelle können länger brauchen)")

    def _test_done(self, code, _status):
        self._test_timer.stop()
        self.b_test.setText("Verbindung testen")
        proc = self._test_proc
        self._test_proc = None
        if proc is None:
            return
        data = bytes(proc.readAllStandardOutput()).decode("utf-8", "replace")
        err = bytes(proc.readAllStandardError()).decode("utf-8", "replace")
        text = strip_ansi(data + err).strip()
        self._test_proc = None
        if self._test_cancelled:
            self.status.setText("Test abgebrochen.")
        elif code == 0 and "OK" in text:
            self.status.setText(f"✓ Verbindung ok ({self._test_seconds} s).")
        else:
            tail = text[-200:] if text else f"Exit-Code {code}"
            self.status.setText("✘ fehlgeschlagen: " + tail)

    def done(self, result):
        if self._test_proc is not None:
            self._test_proc.kill()
        super().done(result)


# ------------------------------------------------------------- Einstellungen

class EinstellungenDialog(QDialog):
    """Einstellungen: Updates von GitHub holen + Schriftgrößen."""

    BEREICHE = [("baum", "Aufgabenbaum"), ("editor", "Editor"),
                ("konsole", "Konsole"), ("agent", "Agent-Chat"),
                ("aufgabe", "Aufgabe / Cheatsheet")]

    def __init__(self, parent, hauptfenster):
        super().__init__(parent)
        self.setWindowTitle("Einstellungen")
        self.hauptfenster = hauptfenster
        self.resize(540, 440)
        v = QVBoxLayout(self)

        gruppe_updates = QGroupBox("Updates")
        vu = QVBoxLayout(gruppe_updates)
        vu.addWidget(QLabel(
            "Sucht neue Aufgaben von GitHub und installiert sie —\n"
            "eigene Lösungen bleiben dabei erhalten."))
        self.btn_update = QPushButton("🔄 Jetzt nach Updates suchen")
        self.btn_update.clicked.connect(self.update_starten)
        vu.addWidget(self.btn_update)
        self.update_status = QLabel("")
        vu.addWidget(self.update_status)
        self.update_ausgabe = Console()
        self.update_ausgabe.setFixedHeight(120)
        vu.addWidget(self.update_ausgabe, 1)
        v.addWidget(gruppe_updates)

        gruppe_schrift = QGroupBox("Schriftgrößen (Punkte — oder Strg+Mausrad\nüber dem Bereich halten)")
        vs = QVBoxLayout(gruppe_schrift)
        self.spins = {}
        for key, label in self.BEREICHE:
            zeile = QHBoxLayout()
            zeile.addWidget(QLabel(label + ":"))
            spin = QSpinBox()
            spin.setRange(7, 24)
            spin.setValue(int(hauptfenster.sizes[key]))
            spin.valueChanged.connect(
                lambda wert, k=key: hauptfenster.set_size(k, wert))
            zeile.addWidget(spin)
            self.spins[key] = spin
            vs.addLayout(zeile)
        v.addWidget(gruppe_schrift)

        gruppe_erscheinung = QGroupBox("Erscheinungsbild")
        ve = QVBoxLayout(gruppe_erscheinung)
        modus = self.hauptfenster.settings.value("theme", "") or "auto"
        self.rb_auto = QRadioButton("Automatisch (folgt dem System)")
        self.rb_hell = QRadioButton("Hell erzwingen")
        self.rb_dunkel = QRadioButton("Dunkel erzwingen")
        fuer = {"auto": self.rb_auto, "hell": self.rb_hell, "dunkel": self.rb_dunkel}
        fuer[modus].setChecked(True)
        for wert, rb in (("auto", self.rb_auto), ("hell", self.rb_hell),
                         ("dunkel", self.rb_dunkel)):
            rb.toggled.connect(
                lambda an, w=wert: self.hauptfenster.apply_theme(w) if an else None)
            ve.addWidget(rb)
        v.addWidget(gruppe_erscheinung)

        row = QHBoxLayout()
        row.addStretch(1)
        b_close = QPushButton("Schließen")
        b_close.clicked.connect(self.accept)
        row.addWidget(b_close)
        v.addLayout(row)

    def update_gestartet(self):
        self.update_status.setText(
            "Update läuft — der Fortschritt erscheint im Feld unten.\n"
            "Der Aufgabenbaum wird danach automatisch aktualisiert.")

    def update_starten(self):
        self.update_ausgabe.clear_output()
        self.hauptfenster.setze_zusatz_ausgabe(self.update_ausgabe)
        self.hauptfenster.do_update()
        self.update_gestartet()

    def done(self, result):
        self.hauptfenster.setze_zusatz_ausgabe(None)
        super().done(result)

    def zurueck(self):
        for spin in self.spins.values():
            spin.setValue(10)


# ------------------------------------------------------------- Hauptfenster

class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("C++ Trainer")
        self.resize(1420, 860)

        self.current_lesson = None      # z. B. "01-eingabe/02-summe"
        self.proc = None                # laufender trainer-Prozess
        self.agent_proc = None          # laufender Agent-Prozess
        self._proc_aborted = False      # Prozess per Abbrechen-Knopf beendet
        self._kill_timer = None         # 2. Versuch (SIGKILL) nach 2 s
        self.last_output = ""           # letzte Ausgabe (für den Agenten)
        self.zusatz_ausgabe = None      # zusätzliches Ausgabe-Feld (Einstellungen)
        self.progress = self._load_progress()

        self.settings = QSettings("cpp-trainer", "trainer-app")
        self.sizes = self._load_sizes()

        # Editoren pro Aufgabe im Speicher behalten: Undo-/Redo-Verlauf,
        # Cursor- und Scrollposition überleben so den Wechsel zwischen
        # Aufgaben (separate Historie je Aufgabe).
        self._editor_cache = {}   # Lektion -> [Editoren]
        self._editor_mtimes = {}  # Pfad -> mtime beim letzten Laden/Speichern
        self._wheel_acc = 0       # Mausrad-Restwinkel für Strg+Mausrad-Zoom

        central = QWidget()
        self.setCentralWidget(central)
        layout = QHBoxLayout(central)
        layout.setContentsMargins(6, 6, 6, 6)

        # --- Baum (links)
        self.tree = QTreeWidget()
        self.tree.setHeaderLabel("Aufgaben")
        self.tree.setFont(monospace(self.sizes["baum"]))
        self.tree.itemClicked.connect(self.tree_clicked)
        self.reload_tree()

        # --- Mitte: Taskleiste + Editor + Konsole/Agent
        center = QWidget()
        center_layout = QVBoxLayout(center)
        center_layout.setContentsMargins(0, 0, 0, 0)

        bar = QHBoxLayout()
        self.btn_build = QPushButton("🛠 Kompilieren")
        self.btn_test = QPushButton("🧪 Testen")
        self.btn_run = QPushButton("▶ Starten")
        self.btn_save = QPushButton("💾 Speichern")
        self.btn_save.setToolTip(
            "Alle geänderten Dateien speichern (Strg+S) — aktiv, sobald etwas "
            "ungespeichert ist")
        self.btn_save.setEnabled(False)
        self.btn_reset = QPushButton("↺ Zurücksetzen")
        self.btn_reset.setToolTip(
            "Aufgabe auf den Originalzustand zurücksetzen (Lösung wird verworfen!)")
        self.btn_undo = QPushButton("↶")
        self.btn_undo.setFixedWidth(34)
        self.btn_undo.setToolTip("Rückgängig (Strg+Z) — Verlauf gilt pro Aufgabe")
        self.btn_redo = QPushButton("↷")
        self.btn_redo.setFixedWidth(34)
        self.btn_redo.setToolTip("Wiederholen (Strg+Shift+Z) — Verlauf gilt pro Aufgabe")
        for w in (self.btn_build, self.btn_test, self.btn_run, self.btn_reset):
            w.setEnabled(False)
        self.btn_undo.setEnabled(False)
        self.btn_redo.setEnabled(False)
        self.btn_build.clicked.connect(self.do_build)
        self.btn_test.clicked.connect(self.do_test)
        self.btn_run.clicked.connect(self.do_run)
        self.btn_save.clicked.connect(self.do_save)
        QShortcut(QKeySequence.StandardKey.Save, self).activated.connect(self.do_save)
        self.btn_reset.clicked.connect(self.do_reset)
        self.btn_undo.clicked.connect(self.do_undo)
        self.btn_redo.clicked.connect(self.do_redo)
        bar.addWidget(self.btn_build)
        bar.addWidget(self.btn_run)
        bar.addWidget(self.btn_test)
        bar.addWidget(self.btn_undo)
        bar.addWidget(self.btn_redo)
        bar.addWidget(self.btn_save)
        bar.addWidget(self.btn_reset)
        bar.addStretch(1)
        self.btn_cheat = QPushButton("❓ Cheatsheet")
        self.btn_cheat.setEnabled(False)
        self.btn_cheat.clicked.connect(self.open_cheatsheet)
        bar.addWidget(self.btn_cheat)
        center_layout.addLayout(bar)

        self.tabs = QTabWidget()
        self.tabs.setFont(monospace(self.sizes["editor"]))
        self.tabs.setDocumentMode(True)
        self.tabs.currentChanged.connect(self.update_undo_redo_buttons)
        # „+" rechts in der Reiterleiste: neue Datei in der Lektion anlegen.
        # (Corner-Widget statt leerem Reiter, damit die bestehende
        #  Reiter-Logik — currentChanged, Undo/Redo — unverändert bleibt.)
        self.btn_neue_datei = QPushButton("+")
        self.btn_neue_datei.setToolTip(
            "Neue Datei in dieser Lektion anlegen (.cpp/.h/.hpp)")
        self.btn_neue_datei.setFlat(True)
        self.btn_neue_datei.setFixedWidth(32)
        self.btn_neue_datei.setFont(monospace(self.sizes["editor"]))
        self.btn_neue_datei.clicked.connect(self.neue_datei_dialog)
        self.tabs.setCornerWidget(self.btn_neue_datei, Qt.Corner.TopRightCorner)
        center_layout.addWidget(self.tabs, 1)

        self.bottom = QTabWidget()
        self.console = Console()
        self.console_input = QLineEdit()
        self.console_input.setPlaceholderText(
            "Eingabe an das laufende Programm … (Enter = senden)")
        self.console_input.setEnabled(False)
        self.console_input.returnPressed.connect(self.send_console_input)
        console_page = QWidget()
        cl = QVBoxLayout(console_page)
        cl.setContentsMargins(0, 0, 0, 0)
        cl.addWidget(self.console, 1)
        input_row = QHBoxLayout()
        input_row.addWidget(self.console_input, 1)
        self.btn_abort = QPushButton("⏹ Abbrechen")
        self.btn_abort.setToolTip(
            "Laufenden Vorgang beenden (Starten/Testen/Kompilieren)")
        self.btn_abort.setEnabled(False)
        self.btn_abort.clicked.connect(self.abort_proc)
        input_row.addWidget(self.btn_abort)
        cl.addLayout(input_row)
        self.bottom.addTab(console_page, "Konsole")
        self.bottom.addTab(self.build_agent_panel(), "Agent")
        btn_clear_view = QPushButton("🧹")
        btn_clear_view.setFixedWidth(34)
        btn_clear_view.setToolTip("Sichtbare Ansicht leeren (Konsole oder Agent-Chat)")
        btn_clear_view.clicked.connect(self.clear_current_view)
        self.bottom.setCornerWidget(btn_clear_view, Qt.Corner.TopRightCorner)
        center_layout.addWidget(self.bottom, 1)

        self.split_vert = QSplitter(Qt.Orientation.Vertical)
        self.split_vert.addWidget(self.tabs)
        self.split_vert.addWidget(self.bottom)
        self.split_vert.setSizes([560, 280])
        center_layout.addWidget(self.split_vert, 1)

        # --- Aufgabe (rechts)
        self.task_title = QLabel("")
        self.task_title.setFont(monospace(self.sizes["aufgabe"]))
        self.task_title.setStyleSheet("font-weight:bold; padding:2px;")
        self.task_browser = QTextBrowser()
        task_widget = QWidget()
        task_layout = QVBoxLayout(task_widget)
        task_layout.setContentsMargins(0, 0, 0, 0)
        titel_zeile = QHBoxLayout()
        titel_zeile.addWidget(self.task_title)
        titel_zeile.addStretch(1)
        self.btn_einstellungen = QPushButton("⚙ Einstellungen")
        self.btn_einstellungen.setToolTip("Einstellungen: Updates & Schriftgrößen")
        self.btn_einstellungen.clicked.connect(self.open_einstellungen)
        titel_zeile.addWidget(self.btn_einstellungen)
        task_layout.addLayout(titel_zeile)
        task_layout.addWidget(self.task_browser, 1)

        self.split_main = QSplitter(Qt.Orientation.Horizontal)
        self.split_main.addWidget(self.tree)
        self.split_main.addWidget(center)
        self.split_main.addWidget(task_widget)
        self.split_main.setSizes([300, 800, 330])
        layout.addWidget(self.split_main)

        self.cheat_windows = []
        self._fenster_wiederherstellen()
        self.apply_all_sizes()

    # ------------------------------------------------------------ Fenster

    def _fenster_wiederherstellen(self):
        """Gespeicherte Größe/Position/Splitter laden — mit Fallback, wenn
        der aktuelle Bildschirm zu klein für die gespeicherte Konfig ist."""
        geo = self.settings.value("win/geometry")
        if geo:
            self.restoreGeometry(geo)
        splitter = self.settings.value("win/splitter")
        if splitter:
            self.split_main.restoreState(splitter)
        vsplitter = self.settings.value("win/vsplitter")
        if vsplitter:
            self.split_vert.restoreState(vsplitter)
        self._an_bildschirm_anpassen()

    def _an_bildschirm_anpassen(self):
        screen = self.screen() or QGuiApplication.primaryScreen()
        avail = screen.availableGeometry()
        # Zu groß für den Bildschirm → auf die verfügbare Fläche verkleinern
        if self.width() > avail.width() or self.height() > avail.height():
            self.resize(min(self.width(), avail.width()),
                        min(self.height(), avail.height()))
        # Position außerhalb (z. B. zweiter Bildschirm weggefallen) → zurückholen
        if not avail.contains(self.frameGeometry().topLeft()):
            self.move(avail.topLeft())

    def _fenster_speichern(self):
        self.settings.setValue("win/geometry", self.saveGeometry())
        self.settings.setValue("win/splitter", self.split_main.saveState())
        self.settings.setValue("win/vsplitter", self.split_vert.saveState())
        self.settings.setValue("win/maximized", self.isMaximized())

    def closeEvent(self, event):
        self.save_all()   # ungespeicherte Änderungen nicht verlieren
        self._fenster_speichern()
        super().closeEvent(event)

    # ------------------------------------------------------------ Baum

    # ------------------------------------------------------------ Baum

    def reload_tree(self):
        self.tree.clear()
        for thema in sorted(os.listdir(LEKTIONEN_DIR)):
            tdir = os.path.join(LEKTIONEN_DIR, thema)
            if not os.path.isdir(tdir):
                continue
            titem = QTreeWidgetItem([thema])
            tf = titem.font(0)
            tf.setBold(True)
            titem.setFont(0, tf)
            titem.setFlags(Qt.ItemFlag.ItemIsEnabled)   # Thema nicht wählbar
            self.tree.addTopLevelItem(titem)
            for lesson in sorted(os.listdir(tdir)):
                ldir = os.path.join(tdir, lesson)
                if not os.path.isdir(ldir):
                    continue
                rel = f"{thema}/{lesson}"
                item = QTreeWidgetItem([lesson_title(ldir)])
                item.setData(0, Qt.ItemDataRole.UserRole, rel)
                titem.addChild(item)
            titem.setExpanded(True)
        self._apply_progress()

    def tree_clicked(self, item, _column):
        rel = item.data(0, Qt.ItemDataRole.UserRole)
        if rel:
            self.load_lesson(rel)

    def load_lesson(self, rel):
        # Ungespeicherte Änderungen sichern, bevor umgehängt wird — sonst
        # gehen getippte Änderungen verloren, wenn man nur kurz in einer
        # anderen Lektion nachsehen will.
        self.save_all()
        self.current_lesson = rel
        ldir = os.path.join(LEKTIONEN_DIR, rel)

        # Reiter neu aufbauen — Editoren bleiben pro Pfad erhalten:
        # Undo-/Redo-Verlauf, Cursor- und Scrollposition bleiben pro Aufgabe
        # erhalten; neue Dateien („+" oder VSCodium) werden ergänzt.
        self._tabs_auffrischen(ldir)

        # Aufgabe
        try:
            with open(os.path.join(ldir, "README.md"), encoding="utf-8") as f:
                readme = f.read()
        except OSError:
            readme = "(keine README.md gefunden)"
        self.task_title.setText(rel)
        self.task_browser.setHtml(md_html(readme))

        self.btn_run.setEnabled(True)
        self.btn_build.setEnabled(True)
        self.btn_test.setEnabled(True)
        self.btn_cheat.setEnabled(True)
        self.console.write_line(f"== Lektion geladen: {rel} ==")
        self.update_undo_redo_buttons()

    def _datei_mtime(self, path):
        try:
            return os.path.getmtime(path)
        except OSError:
            return None

    def _erzeuge_editor(self, path):
        """Neuen Editor für eine Datei anlegen (Highlighter, Zeilennummern)."""
        editor = CodeEditor()
        editor.setFont(monospace(self.sizes["editor"]))
        try:
            with open(path, encoding="utf-8") as f:
                editor.setPlainText(f.read())
        except OSError as e:
            editor.setPlainText(f"(Datei konnte nicht gelesen werden: {e})")
        editor.setProperty("path", path)
        editor.document().setModified(False)
        editor.document().modificationChanged.connect(self.update_save_button)
        editor.undoAvailable.connect(self.update_undo_redo_buttons)
        editor.redoAvailable.connect(self.update_undo_redo_buttons)
        editor.hl = CppHighlighter(editor.document())
        editor.document().setDefaultFont(monospace(self.sizes["editor"]))
        fm = editor.fontMetrics()
        editor.setTabStopDistance(fm.horizontalAdvance(" ") * 4)
        self._editor_mtimes[path] = self._datei_mtime(path)
        return editor

    def _editoren_einhaengen(self, editoren):
        for editor in editoren:
            self.tabs.addTab(editor, os.path.basename(str(editor.property("path"))))

    # ------------------------------------------------------------ neue Datei

    @staticmethod
    def _lektionsdateien(ldir):
        """Quelldateien der Lektion: main.cpp zuerst, dann Rest."""
        files = sorted(glob.glob(os.path.join(ldir, "*.cpp"))) + \
                sorted(glob.glob(os.path.join(ldir, "*.h"))) + \
                sorted(glob.glob(os.path.join(ldir, "*.hpp")))
        files.sort(key=lambda p: (os.path.basename(p) != "main.cpp", p))
        return files

    def _tabs_auffrischen(self, ldir):
        """Datei-Reiter der Lektion neu aufbauen (main.cpp zuerst).

        Editoren werden pro Pfad wiederverwendet; neue Dateien (frisch über
        „+" oder in VSCodium angelegt) werden ergänzt, extern geänderte
        frisch eingelesen.
        """
        while self.tabs.count():
            self.tabs.removeTab(self.tabs.count() - 1)

        files = self._lektionsdateien(ldir)
        vorhanden = {str(e.property("path")): e
                     for e in self._editor_cache.get(self.current_lesson, [])}
        editoren = []
        for path in files:
            editor = vorhanden.pop(path, None)
            if editor is None:
                editor = self._erzeuge_editor(path)
            else:
                self._editor_extern_pruefen(editor, path)
            editoren.append(editor)
        self._editor_cache[self.current_lesson] = editoren
        self._editoren_einhaengen(editoren)

    def _editor_extern_pruefen(self, editor, path):
        """Extern geändert (z. B. in VSCodium)? Dann die Ansicht auffrischen."""
        mtime = self._datei_mtime(path)
        if mtime == self._editor_mtimes.get(path):
            return
        if editor.document().isModified():
            self.console.write_line(
                f"Hinweis: {os.path.basename(path)} wurde außerhalb "
                "geändert — beim nächsten Speichern gewinnt der Stand "
                "im Editor.", color=SCHEME["warn"])
        else:
            try:
                with open(path, encoding="utf-8") as f:
                    editor.setPlainText(f.read())
            except OSError as e:
                self.console.write_line(
                    f"Datei konnte nicht gelesen werden: {e}",
                    color=SCHEME["error"])
        self._editor_mtimes[path] = mtime

    def neue_datei_dialog(self):
        """„+" in der Reiterleiste: leere Datei in der Lektion anlegen."""
        if not self.current_lesson:
            self.console.write_line(
                "Erst eine Lektion laden, dann eine neue Datei anlegen.",
                color=SCHEME["warn"])
            return
        ldir = os.path.join(LEKTIONEN_DIR, self.current_lesson)

        name, ok = QInputDialog.getText(
            self, "Neue Datei",
            "Dateiname (z. B. helfer.h oder rechner.cpp):")
        if not ok:
            return
        gut, grund = _neue_datei_pruefen(name)
        if not gut:
            self.console.write_line(f"Neue Datei: {grund}",
                                    color=SCHEME["error"])
            return
        name = name.strip()
        path = os.path.join(ldir, name)
        if os.path.exists(path):
            self.console.write_line(
                f"Neue Datei: {name} existiert bereits — nichts angelegt.",
                color=SCHEME["warn"])
            return
        try:
            with open(path, "w", encoding="utf-8"):
                pass
        except OSError as e:
            self.console.write_line(f"Datei konnte nicht angelegt werden: {e}",
                                    color=SCHEME["error"])
            return

        # Reiter auffrischen (neuer Editor mit Pfad landet im Cache), den
        # neuen Reiter selektieren und kurz einordnen, wie es weitergeht.
        self._tabs_auffrischen(ldir)
        for i in range(self.tabs.count()):
            editor = self.tabs.widget(i)
            if str(editor.property("path")) == path:
                self.tabs.setCurrentIndex(i)
                break
        self.console.write_line(f"== Neue Datei angelegt: {name} ==")
        if name.endswith((".h", ".hpp")):
            self.console.write_line(
                f"Tipp: in {name} Deklarationen (Verträge) schreiben und mit "
                f'#include "{name}" einbinden — siehe Thema 07-header.')

    # ------------------------------------------------------------ Dateien

    def open_einstellungen(self):
        dlg = EinstellungenDialog(self, self)
        dlg.exec()
        self.update_save_button()

    def clear_current_view(self):
        if self.bottom.currentIndex() == 0:
            self.console.clear_output()
        else:
            self.agent_chat.clear_chat()

    def update_save_button(self, _modified=False):
        """💾 aktiv, sobald ein offener Tab ungespeicherte Änderungen hat."""
        dirty = any(editor.document().isModified()
                    for editoren in self._editor_cache.values()
                    for editor in editoren)
        self.btn_save.setEnabled(dirty)

    def update_undo_redo_buttons(self, *_):
        """↶/↷ je nach Undo-/Redo-Verlauf des sichtbaren Editors aktivieren."""
        editor = self.tabs.currentWidget()
        if editor is None:
            self.btn_undo.setEnabled(False)
            self.btn_redo.setEnabled(False)
            return
        self.btn_undo.setEnabled(editor.document().isUndoAvailable())
        self.btn_redo.setEnabled(editor.document().isRedoAvailable())

    def do_undo(self):
        editor = self.tabs.currentWidget()
        if editor is not None:
            editor.undo()

    def do_redo(self):
        editor = self.tabs.currentWidget()
        if editor is not None:
            editor.redo()

    def save_all(self):
        for editoren in self._editor_cache.values():
            for editor in editoren:
                path = editor.property("path")
                if path and editor.document().isModified():
                    try:
                        with open(path, "w", encoding="utf-8") as f:
                            f.write(editor.toPlainText())
                    except OSError as e:
                        self.console.write_line(
                            f"Speichern fehlgeschlagen: {path}: {e}",
                            color=SCHEME["error"])
                    else:
                        editor.document().setModified(False)
                        # mtime nachführen, damit der eigene Speichern nicht
                        # als "externe Änderung" erkannt wird.
                        self._editor_mtimes[path] = self._datei_mtime(path)

    # ------------------------------------------------------------ Fortschritt

    def _load_progress(self):
        try:
            with open(PROGRESS_FILE, encoding="utf-8") as f:
                data = json.load(f)
            return set(data.get("solved", []))
        except (OSError, ValueError):
            return set()

    def _save_progress(self):
        try:
            with open(PROGRESS_FILE, "w", encoding="utf-8") as f:
                json.dump({"solved": sorted(self.progress)}, f, indent=2)
        except OSError as e:
            self.console.write_line(
                f"Fortschritt konnte nicht gespeichert werden: {e}", color="#c62828")

    def _apply_progress(self):
        total = 0
        solved = 0
        for i in range(self.tree.topLevelItemCount()):
            titem = self.tree.topLevelItem(i)
            for j in range(titem.childCount()):
                litem = titem.child(j)
                rel = litem.data(0, Qt.ItemDataRole.UserRole)
                if not rel:
                    continue
                total += 1
                title = lesson_title(os.path.join(LEKTIONEN_DIR, rel))
                if rel in self.progress:
                    solved += 1
                    litem.setText(0, "✔ " + title)
                    litem.setForeground(0, QBrush(QColor(SCHEME["success"])))
                else:
                    litem.setText(0, title)
                    litem.setForeground(0, QBrush(QColor(SCHEME["text"])))
        self.tree.setHeaderLabels([f"Aufgaben — {solved}/{total} gelöst"])

    # ------------------------------------------------------------ Schriftgrößen

    def _load_sizes(self):
        standard = {"baum": 10, "editor": 10, "konsole": 10, "agent": 10,
                    "aufgabe": 10}
        sizes = {}
        for k, v in standard.items():
            sizes[k] = int(self.settings.value(f"sizes/{k}", v))
        return sizes

    def _save_sizes(self):
        try:
            for k, v in self.sizes.items():
                self.settings.setValue(f"sizes/{k}", v)
        except OSError as e:
            self.console.write_line(
                f"Schriftgrößen konnten nicht gespeichert werden: {e}", color="#c62828")

    def set_size(self, key, value):
        self.sizes[key] = int(value)
        self._save_sizes()
        self.apply_all_sizes()

    def apply_theme(self, modus):
        self.save_all()
        theme_anwenden(QApplication.instance(), modus)
        farbschema()
        self.apply_all_sizes()
        self._apply_progress()   # Baum-Einträge in den neuen Farben neu zeichnen
        self.settings.setValue("theme", modus)
        # Editoren neu aufbauen, damit die Syntax-Highlighting-Farben zum
        # neuen Theme passen (Undo-Verlauf geht dabei verloren).
        self._editor_cache.clear()
        self._editor_mtimes.clear()
        if self.current_lesson:
            self.load_lesson(self.current_lesson)

    def apply_all_sizes(self):
        s = self.sizes
        self.tree.setFont(monospace(s["baum"]))
        self.tabs.setFont(monospace(s["editor"]))
        # Alle Cached-Editoren ansprechen — nicht nur die sichtbaren Tabs.
        for editoren in self._editor_cache.values():
            for ed in editoren:
                ed.setFont(monospace(s["editor"]))
                ed.document().setDefaultFont(monospace(s["editor"]))
                fm = ed.fontMetrics()
                ed.setTabStopDistance(fm.horizontalAdvance(" ") * 4)
                if hasattr(ed, "_leistenbreite_aktualisieren"):
                    ed._leistenbreite_aktualisieren()
        self.console.setFont(monospace(s["konsole"]))
        self.console_input.setFont(monospace(s["konsole"]))
        self.agent_chat.setFont(monospace(s["agent"]))
        self.agent_input.setFont(monospace(s["agent"]))
        self.agent_input.setFixedHeight(
            int(3.4 * self.agent_input.fontMetrics().height()))
        self.task_title.setFont(monospace(s["aufgabe"]))
        self.task_browser.setFont(monospace(s["aufgabe"]))
        for win in self.cheat_windows:
            for tb in win.findChildren(QTextBrowser):
                tb.setFont(monospace(s["aufgabe"]))

    # ------------------------------------------------------------ Prozesse

    def set_busy(self, busy):
        for b in (self.btn_build, self.btn_test, self.btn_run, self.btn_reset):
            b.setEnabled(not busy)
        self.console_input.setEnabled(busy)
        self.btn_abort.setEnabled(busy and self.proc is not None)
        self.agent_send_btn.setEnabled(self.agent_proc is None and not busy)

    def setze_zusatz_ausgabe(self, widget):
        """Zusätzliches Ausgabe-Feld (z. B. im Einstellungen-Dialog)."""
        self.zusatz_ausgabe = widget

    def _git_head(self):
        try:
            r = subprocess.run(["git", "-C", ROOT, "rev-parse", "HEAD"],
                               capture_output=True, text=True, timeout=10)
            return r.stdout.strip() if r.returncode == 0 else None
        except (OSError, subprocess.TimeoutExpired):
            return None

    def run_process(self, cmd, kind="build", lesson=None, stdin_text=None,
                    header=None, interactive=False):
        if self.proc is not None:
            return
        self.save_all()
        if header:
            self.console.write_line(header)
        self.proc_kind = kind
        self.proc_lesson = lesson
        self.last_output = ""
        self._head_vorher = self._git_head() if kind == "update" else None
        self.proc = QProcess(self)
        self.proc.setWorkingDirectory(ROOT)
        self.proc.readyReadStandardOutput.connect(self._proc_stdout)
        self.proc.readyReadStandardError.connect(self._proc_stderr)
        self.proc.finished.connect(self._proc_finished)
        self.set_busy(True)
        self.bottom.setCurrentIndex(0)   # Ausgaben erscheinen in der Konsole
        self.update_save_button()
        self.proc.start(cmd[0], cmd[1:])
        if interactive:
            pass   # stdin bleibt offen — die Eingabezeile unten füttert das Programm
        elif stdin_text is not None:
            self.proc.write(stdin_text.encode("utf-8"))
            self.proc.closeWriteChannel()
        else:
            self.proc.closeWriteChannel()

    def _proc_stdout(self):
        data = bytes(self.proc.readAllStandardOutput()).decode("utf-8", "replace")
        self.last_output += data
        self.console.write(data)
        if self.zusatz_ausgabe is not None:
            self.zusatz_ausgabe.write(data)

    def _proc_stderr(self):
        data = bytes(self.proc.readAllStandardError()).decode("utf-8", "replace")
        self.last_output += data
        self.console.write(data)
        if self.zusatz_ausgabe is not None:
            self.zusatz_ausgabe.write(data)

    def _proc_finished(self, code, _status):
        if self._kill_timer is not None:
            self._kill_timer.stop()
            self._kill_timer = None
        self.console.flush()
        if self._proc_aborted:
            self._proc_aborted = False
            self.console.write_line("== abgebrochen ==", color=SCHEME["warn"])
        else:
            color = "#2e7d32" if code == 0 else "#c62828"
            self.console.write_line(f"== beendet (Exit-Code {code}) ==",
                                    color=color)
        kind = getattr(self, "proc_kind", "")
        lesson = getattr(self, "proc_lesson", None)
        self.proc = None
        self.set_busy(False)

        if kind == "update":
            # Dateien können sich geändert haben — alle Cached-Editoren
            # (inkl. Undo-Verläufe) verwerfen und neu laden.
            self._editor_cache.clear()
            self._editor_mtimes.clear()
            self.reload_tree()
            if (self.current_lesson
                    and os.path.isdir(os.path.join(LEKTIONEN_DIR, self.current_lesson))):
                self.load_lesson(self.current_lesson)

        if kind == "update":
            head_nachher = self._git_head()
            if (self._head_vorher is not None and head_nachher is not None
                    and head_nachher != self._head_vorher):
                hinweis = ("Der Projektstand hat sich geändert — bitte die App "
                           "schließen und neu starten (Icon), damit alles "
                           "geladen wird.")
                self.console.write_line(hinweis, color=SCHEME["warn"])
                if self.zusatz_ausgabe is not None:
                    self.zusatz_ausgabe.write_line(hinweis, color=SCHEME["warn"])

        if kind == "reset":
            self.progress = self._load_progress()
            self._apply_progress()
            self.reload_tree()
            # Cached-Editor der zurückgesetzten Aufgabe verwerfen — der
            # Inhalt wird von der Platte neu geladen (Undo-Verlauf leer).
            if lesson:
                self._editor_cache.pop(lesson, None)
                basis = os.path.join(LEKTIONEN_DIR, lesson) + os.sep
                for p in [k for k in self._editor_mtimes if k.startswith(basis)]:
                    del self._editor_mtimes[p]
            if (self.current_lesson
                    and os.path.isdir(os.path.join(LEKTIONEN_DIR, self.current_lesson))):
                self.load_lesson(self.current_lesson)

        # Fortschritt: Testlauf komplett bestanden → Aufgabe abgeschlossen
        if (kind == "test" and lesson and code == 0
                and "✔" in self.last_output and "✘" not in self.last_output
                and "FEHLGESCHLAGEN" not in self.last_output):
            if lesson not in self.progress:
                self.progress.add(lesson)
                self._save_progress()
                self._apply_progress()
                self.console.write_line(
                    "🎉 Alle Tests bestanden — Aufgabe als abgeschlossen markiert!",
                    color="#2e7d32")
            else:
                self.console.write_line("🎉 Alle Tests bestanden!",
                                        color="#2e7d32")

    def abort_proc(self):
        """Laufenden Vorgang abbrechen (Abbrechen-Knopf an der Konsole)."""
        proc = self.proc
        if proc is None:
            return
        self._proc_aborted = True
        self.console.write_line("== Abbruch angefordert ==",
                                color=SCHEME["warn"])
        proc.terminate()          # SIGTERM — ordentlich beenden
        if self._kill_timer is not None:
            self._kill_timer.stop()
        self._kill_timer = QTimer(self)
        self._kill_timer.setSingleShot(True)
        self._kill_timer.timeout.connect(self._proc_force_kill)
        self._kill_timer.start(2000)

    def _proc_force_kill(self):
        """2. Versuch: Programm ignoriert SIGTERM → hart töten (SIGKILL)."""
        proc = self.proc
        if proc is None or proc.state() == QProcess.ProcessState.NotRunning:
            return
        self.console.write_line(
            "== reagiert nicht — Abbruch wird erzwungen ==",
            color=SCHEME["warn"])
        proc.kill()               # SIGKILL

    def send_console_input(self):
        """Zeile aus der Eingabezeile an das laufende Programm weiterreichen."""
        line = self.console_input.text()
        self.console_input.clear()
        if self.proc is None or not line:
            return
        self.console.write_line("> " + line, color=SCHEME["user"])
        self.proc.write((line + "\n").encode("utf-8"))

    def do_save(self):
        if not self.current_lesson:
            return
        self.save_all()
        self.console.write_line("Gespeichert.", color=SCHEME["success"])

    def do_build(self):
        self.run_process([TRAINER, "build", self.current_lesson], kind="build",
                         lesson=self.current_lesson,
                         header=f"\n== Kompilieren: {self.current_lesson} ==")

    def do_test(self):
        self.run_process([TRAINER, "test", self.current_lesson], kind="test",
                         lesson=self.current_lesson,
                         header=f"\n== Testen: {self.current_lesson} ==")

    def do_reset(self):
        if not self.current_lesson:
            return
        antwort = QMessageBox.question(
            self, "Aufgabe zurücksetzen",
            "Die bearbeiteten Dateien dieser Lektion werden verworfen und auf "
            "den Originalzustand zurückgesetzt.\n\nFortfahren?",
            QMessageBox.StandardButton.Yes | QMessageBox.StandardButton.Cancel,
            QMessageBox.StandardButton.Cancel)
        if antwort != QMessageBox.StandardButton.Yes:
            return
        self.run_process([TRAINER, "reset", self.current_lesson, "--ja"],
                         kind="reset", lesson=self.current_lesson,
                         header=f"\n== Zurücksetzen: {self.current_lesson} ==")

    def do_update(self):
        self.run_process([TRAINER, "update"], kind="update",
                         header="\n== Updates von GitHub holen ==")

    def do_run(self):
        bin_path = os.path.join(LEKTIONEN_DIR, self.current_lesson, "build", "app")
        # "exec" ersetzt die bash durch das Übungsprogramm, damit der
        # Abbrechen-Knopf das Programm selbst trifft (und nicht nur die
        # bash-Hülle, die dann als Waisenprozess weiterliefe).
        cmd = ["/bin/bash", "-c", " ".join([
            shlex.quote(TRAINER), "build", shlex.quote(self.current_lesson),
            "&&", "exec", shlex.quote(bin_path)])]
        self.run_process(cmd, kind="run", lesson=self.current_lesson,
                         interactive=True,
                         header="\n== Starten (interaktiv — Eingaben unten tippen) ==")

    # ------------------------------------------------------------ Agent

    def build_agent_panel(self):
        widget = QWidget()
        layout = QVBoxLayout(widget)
        layout.setContentsMargins(0, 0, 0, 0)

        self.agent_chat = Chat()
        layout.addWidget(self.agent_chat, 1)

        quick = QHBoxLayout()
        b1 = QPushButton("Testfehler erklären")
        b1.clicked.connect(lambda: self.agent_send(
            "Warum schlägt mein Test fehl? Erkläre mir den Fehler und gib "
            "mir einen Hinweis — keine vollständige Lösung.", attach_console=True))
        b2 = QPushButton("Hinweis geben")
        b2.clicked.connect(lambda: self.agent_send(
            "Gib mir einen gestuften Hinweis für die aktuelle Lektion — "
            "keine vollständige Lösung."))
        b3 = QPushButton("Code erklären")
        b3.clicked.connect(lambda: self.agent_send(
            "Erkläre mir kurz, was mein aktueller Code in dieser Lektion "
            "macht, und ob er zur Aufgabe passt."))
        for b in (b1, b2, b3):
            quick.addWidget(b)
        btn_config = QPushButton("⚙ Konfiguration")
        btn_config.setToolTip("Agent-Konfiguration: Modell wählen, Status prüfen")
        btn_config.clicked.connect(self.open_config)
        quick.addWidget(btn_config)
        btn_clear = QPushButton("🧹 Verlauf")
        btn_clear.setToolTip("Chat-Anzeige leeren — der Agent erinnert sich weiterhin an die Lektion")
        btn_clear.clicked.connect(self.agent_clear_chat)
        quick.addWidget(btn_clear)
        quick.addStretch(0)
        layout.addLayout(quick)

        self.model_label = QLabel("")
        self.update_model_label()
        layout.addWidget(self.model_label)

        input_row = QHBoxLayout()
        self.agent_input = QPlainTextEdit()
        self.agent_input.setPlaceholderText(
            "Frage an den Agenten …  (Strg+Return = senden)")
        self.agent_input.setFixedHeight(
            int(3.2 * self.agent_input.fontMetrics().height()))
        self.agent_input.installEventFilter(self)
        input_row.addWidget(self.agent_input, 1)

        btns = QVBoxLayout()
        self.agent_send_btn = QPushButton("Senden")
        self.agent_send_btn.clicked.connect(self.agent_send_from_input)
        self.agent_abort_btn = QPushButton("Abbrechen")
        self.agent_abort_btn.setEnabled(False)
        self.agent_abort_btn.clicked.connect(self.agent_abort)
        btns.addWidget(self.agent_send_btn)
        btns.addWidget(self.agent_abort_btn)
        input_row.addLayout(btns)
        layout.addLayout(input_row)

        self.agent_chat.add_system(
            "Agent bereit. Lektion laden und fragen — der Agent kennt die "
            "Projektregeln (AGENTS.md) und gibt gestufte Hinweise statt "
            "fertiger Lösungen.",
        )
        return widget

    def agent_clear_chat(self):
        self.agent_chat.clear_chat()

    def open_config(self):
        dlg = ConfigDialog(self, self.settings,
                           (self.settings.value("model", "") or "").strip())
        if dlg.exec():
            model = dlg.model.currentText().strip()
            self.settings.setValue("model", model)
            preprompt = dlg.preprompt_edit.toPlainText().strip()
            self.settings.setValue("preprompt", preprompt)
            self.update_model_label()

    def update_model_label(self):
        model = (self.settings.value("model", "") or "").strip()
        self.model_label.setText(
            "Modell: " + (model if model else "OpenCode-Standard (über ⚙ änderbar)"))

    def agent_send_from_input(self):
        text = self.agent_input.toPlainText().strip()
        if text:
            self.agent_input.setPlainText("")
            self.agent_send(text)

    def eventFilter(self, obj, event):
        if obj is self.agent_input and event.type() == QEvent.Type.KeyPress:
            if (event.modifiers() & Qt.KeyboardModifier.ControlModifier
                    and event.key() in (Qt.Key.Key_Return, Qt.Key.Key_Enter)):
                self.agent_send_from_input()
                return True
        # Strg+Mausrad: Schriftgröße des Bereichs unter der Maus ändern
        if (event.type() == QEvent.Type.Wheel
                and event.modifiers() & Qt.KeyboardModifier.ControlModifier):
            key = self.bereich_fuer_widget(obj)
            if key:
                delta = event.angleDelta().y()
                self._wheel_acc += delta
                schritte = int(self._wheel_acc / 120)
                if schritte:
                    self._wheel_acc -= schritte * 120
                    neu = max(7, min(24, self.sizes[key] + schritte))
                    if neu != self.sizes[key]:
                        self.set_size(key, neu)
                return True   # Zoomen, nicht scrollen
            self._wheel_acc = 0
        return super().eventFilter(obj, event)

    def bereich_fuer_widget(self, w):
        """Schriftgrößen-Schlüssel des Bereichs, in dem das Widget liegt."""
        while w is not None:
            if w is self.tree:
                return "baum"
            if w is self.tabs or w is self.tabs.tabBar() or self._ist_editor(w):
                return "editor"
            if w is self.console:
                return "konsole"
            if w is self.bottom:
                return "agent" if self.bottom.currentIndex() == 1 else "konsole"
            if w is self.agent_chat or w is self.agent_input:
                return "agent"
            if w is self.task_browser or w is self.task_title:
                return "aufgabe"
            if isinstance(w, QTextBrowser):   # Cheatsheet-Fenster
                return "aufgabe"
            w = w.parentWidget()
        return None

    def _ist_editor(self, w):
        return any(w in editoren for editoren in self._editor_cache.values())

    def agent_abort(self):
        if self.agent_proc is not None:
            self.agent_proc.kill()

    def editor_kontext(self):
        """Zeilen-Kontext für den Agenten: offene Datei + Cursor-Zeile."""
        editor = self.tabs.currentWidget()
        if editor is None:
            return ""
        datei = os.path.basename(str(editor.property("path") or "main.cpp"))
        zeile = editor.textCursor().blockNumber() + 1
        return (f"\n[Editor: offene Datei {datei}, Cursor in Zeile {zeile} "
                "- beziehe dich bei Hinweisen auf Zeilennummern]")

    def agent_send(self, question, attach_console=False):
        if self.agent_proc is not None:
            return
        if not self.current_lesson:
            self.agent_chat.add_system("erst eine Lektion im Baum wählen.")
            return
        self.save_all()

        prompt = question
        preprompt = (self.settings.value("preprompt", "") or "").strip()
        if preprompt:
            prompt = ("[Vorgabe des Nutzers — gilt für alle deine Antworten: "
                      + preprompt + "]\n\n" + prompt)
        if attach_console and self.last_output.strip():
            tail = "\n".join(self.last_output.strip().splitlines()[-60:])
            prompt += "\n\n[Letzte Ausgabe des Trainer-Skripts]:\n" + tail
        lesson_abs = os.path.join(LEKTIONEN_DIR, self.current_lesson)
        prompt += f"\n\n[Aktuelle Lektion: {lesson_abs}]"
        prompt += self.editor_kontext()

        slug = re.sub(r"[^a-z0-9]+", "_", self.current_lesson.lower()).strip("_")
        session_id = "ses_trainer_v2_" + slug

        args = [OPENCODE, "run", "--standalone", "-s", session_id]
        model = (self.settings.value("model", "") or "").strip()
        if model:
            args += ["-m", model]
        args += ["--auto", prompt]

        note = "  (+ letzte Testausgabe)" if attach_console else ""
        self.agent_chat.add_user(question + note)
        self.agent_chat.begin_agent()
        model_name = model if model else "OpenCode-Standard"
        self.agent_chat.update_agent(
            f"… denkt (Modell: {model_name}) — Abbrechen möglich …")

        self.agent_proc = QProcess(self)
        self.agent_proc.setWorkingDirectory(ROOT)
        self.agent_proc.readyReadStandardOutput.connect(self._agent_stdout)
        self.agent_proc.readyReadStandardError.connect(self._agent_stderr)
        self.agent_proc.finished.connect(self._agent_finished)
        self.agent_proc.errorOccurred.connect(self._agent_error)
        self.agent_send_btn.setEnabled(False)
        self.agent_abort_btn.setEnabled(True)
        self.agent_raw = ""
        self.agent_text = ""
        self.agent_proc.start(OPENCODE, args[1:])
        self.agent_proc.closeWriteChannel()   # stdin schließen — kein Warten

    def _agent_stdout(self):
        data = strip_ansi(bytes(self.agent_proc.readAllStandardOutput()).decode("utf-8", "replace"))
        self.agent_raw += data
        lines = self.agent_raw.split("\n")
        self.agent_raw = lines[-1]
        for line in lines[:-1]:
            s = line.strip()
            if s.startswith(">") or not s:
                continue
            self.agent_text += line + "\n"
            self.agent_chat.update_agent(self.agent_text)

    def _agent_stderr(self):
        data = strip_ansi(bytes(self.agent_proc.readAllStandardError()).decode("utf-8", "replace"))
        for line in data.splitlines():
            s = line.strip()
            if not s:
                continue
            if "Error" in s or "limit" in s.lower() or "fatal" in s.lower():
                self.agent_chat.add_error(s)

    def _agent_error(self, err):
        if err != QProcess.ProcessError.FailedToStart:
            return
        self.agent_chat.add_error(
            "opencode konnte nicht gestartet werden - ./install.sh ausfuehren "
            "oder opencode einmal im Terminal starten.")
        self.agent_proc = None
        self.agent_send_btn.setEnabled(True)
        self.agent_abort_btn.setEnabled(False)

    def _agent_finished(self, code, _status):
        if self.agent_text.strip():
            self.agent_chat.finish_agent(self.agent_text.rstrip())
        else:
            self.agent_chat.add_system(f"— Agent beendet (Exit-Code {code}) —")
        self.agent_proc = None
        self.agent_send_btn.setEnabled(True)
        self.agent_abort_btn.setEnabled(False)

    # ------------------------------------------------------------ Cheatsheet

    def open_cheatsheet(self):
        if not self.current_lesson:
            return
        thema = self.current_lesson.split("/")[0]
        path = os.path.join(LEKTIONEN_DIR, thema, "CHEATSHEET.md")
        try:
            with open(path, encoding="utf-8") as f:
                content = f.read()
        except OSError as e:
            self.console.write_line(f"Cheatsheet nicht gefunden: {e}", color="#c62828")
            return
        win = QMainWindow(self)
        win.setWindowTitle(f"Cheatsheet — {thema}")
        win.resize(760, 820)
        browser = QTextBrowser()
        browser.setFont(monospace(self.sizes["aufgabe"]))
        browser.setHtml(md_html(content))
        win.setCentralWidget(browser)
        win.show()
        self.cheat_windows.append(win)


OPENCODE = "opencode"


# ------------------------------------------------------------ Start

def smoke(w):
    themes = w.tree.topLevelItemCount()
    lessons = sum(w.tree.topLevelItem(i).childCount() for i in range(themes))
    print(f"Themen: {themes}, Lektionen: {lessons}")
    if themes < 7 or lessons < 25:
        return 1
    w.load_lesson("01-eingabe/02-summe")
    if w.tabs.count() != 1 or "Summe" not in w.task_browser.toPlainText():
        print("Laden fehlgeschlagen")
        return 1
    if "TODO" not in w.tabs.widget(0).toPlainText():
        print("Editor-Inhalt falsch")
        return 1
    r = subprocess.run([TRAINER, "build", "01-eingabe/01-hallo-welt"],
                       cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        print("build fehlgeschlagen:", r.stderr)
        return 1
    print("build: OK")
    print("SMOKE OK")
    return 0


def w_settings_theme():
    return QSettings("cpp-trainer", "trainer-app").value("theme", "") or "auto"


def main():
    if "--smoke" in sys.argv:
        os.environ.setdefault("QT_QPA_PLATFORM", "offscreen")
    app = QApplication(sys.argv)
    app.setApplicationName("C++ Trainer")
    app.setDesktopFileName("cpp-trainer")
    icon_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "icon.png")
    if os.path.exists(icon_path):
        app.setWindowIcon(QIcon(icon_path))

    _THEME_VORGABE["stil"] = app.style().objectName()
    _THEME_VORGABE["palette"] = QPalette(app.palette())
    theme_anwenden(app, w_settings_theme())
    farbschema()   # SCHEME (Baum/Konsole/Hervorhebung) an die Start-Palette anpassen

    w = MainWindow()
    app.installEventFilter(w)   # Strg+Mausrad: Schriftgröße je Bereich
    maximiert = w.settings.value("win/maximized", False, type=bool)
    if "--smoke" in sys.argv:
        return smoke(w)
    if maximiert:
        w.showMaximized()
    else:
        w.show()
    return app.exec()


if __name__ == "__main__":
    sys.exit(main())
