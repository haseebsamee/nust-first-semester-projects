# ================= 1. IMPORTS =================
import sys, json, os, random

# Requires PyQt6:  pip install PyQt6
from PyQt6.QtCore import Qt, QTimer, QRectF
from PyQt6.QtGui import QPainter, QColor, QPen, QBrush, QLinearGradient, QFont
from PyQt6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QGridLayout, QPushButton, QLabel, QFrame, QProgressBar,
    QStackedWidget, QDialog, QMessageBox
)

# ================= 2. FILE HANDLING (JSON) =================
BASE_DIR = os.path.dirname(sys.executable) if getattr(sys, "frozen", False) else os.path.dirname(os.path.abspath(__file__))
DATA_FILE = os.path.join(BASE_DIR, "game_data.json")
VALID_DIFFS = ("Rookie", "Pro", "Master")
NUM_KEYS = ("games", "wins", "draws", "streak", "best_streak", "stars", "hints", "gifts", "gems")
DEFAULT_DATA = {
    "games": 0, "wins": 0, "draws": 0, "streak": 0, "best_streak": 0,
    "stars": 25, "hints": 2, "gifts": 0, "gems": 0,
    "difficulty": "Rookie", "timer_on": True, "history": []
}

def load_data():
    """Load and validate saved stats, match history, and settings from JSON."""
    data = DEFAULT_DATA.copy()
    data["history"] = []
    if os.path.exists(DATA_FILE):
        try:
            with open(DATA_FILE, "r", encoding="utf-8") as f:
                saved = json.load(f)
            if isinstance(saved, dict): data.update(saved)
        except Exception:
            fallback = DEFAULT_DATA.copy()
            fallback["history"] = []
            return fallback

    # Validate settings and numeric fields so tampered files never crash the game
    if data["difficulty"] not in VALID_DIFFS: data["difficulty"] = "Rookie"
    if not isinstance(data["timer_on"], bool): data["timer_on"] = True
    for k in NUM_KEYS:
        if isinstance(data[k], bool) or not isinstance(data[k], int) or data[k] < 0:
            data[k] = DEFAULT_DATA[k]
    data["gems"] = min(24, data["gems"])
    data["gifts"] = data["gifts"] % 5
    if not isinstance(data["history"], list): data["history"] = []
    return data

def save_data(data):
    """Save current player stats, history, and settings to JSON."""
    try:
        with open(DATA_FILE, "w", encoding="utf-8") as f:
            json.dump(data, f, indent=2)
    except OSError:
        pass

# ================= 3. GAME RULES & WIN CHECK =================
WIN_LINES = [
    (0, 1, 2), (3, 4, 5), (6, 7, 8),  # Rows
    (0, 3, 6), (1, 4, 7), (2, 5, 8),  # Columns
    (0, 4, 8), (2, 4, 6)              # Diagonals
]

def check_winner(board):
    """Return (winner_mark, winning_cells) or (None, [])."""
    for a, b, c in WIN_LINES:
        if board[a] in ("X", "O") and board[a] == board[b] == board[c]:
            return board[a], [a, b, c]
    return None, []

# ================= 4. AI ENGINE (ROOKIE, PRO, MASTER) =================
def find_win(board, mark):
    """Return an empty square index that wins immediately for mark, or None."""
    for i, val in enumerate(board):
        if val == "":
            board[i] = mark
            w, _ = check_winner(board)
            board[i] = ""
            if w == mark: return i
    return None

def minimax(board, is_max, ai, hu, depth=0):
    """Recursive Minimax algorithm that works for either X or O."""
    w, _ = check_winner(board)
    if w == ai: return 10 - depth
    if w == hu: return depth - 10
    if "" not in board: return 0

    best = -99 if is_max else 99
    for i in range(9):
        if board[i] == "":
            board[i] = ai if is_max else hu
            score = minimax(board, not is_max, ai, hu, depth + 1)
            board[i] = ""
            best = max(best, score) if is_max else min(best, score)
    return best

def pick_ai_move(board, ai, hu, diff):
    """Choose a move index for Rookie, Pro, or Master AI."""
    empty = [i for i, v in enumerate(board) if v == ""]
    if not empty: return None
    if diff == "Rookie": return random.choice(empty)

    # Pro & Master: take an immediate win or block opponent win
    for mark in (ai, hu):
        idx = find_win(board, mark)
        if idx is not None: return idx

    # Master: test every empty square with full Minimax
    if diff == "Master":
        best_score, best_move = -99, empty[0]
        for i in empty:
            board[i] = ai
            score = minimax(board, False, ai, hu)
            board[i] = ""
            if score > best_score: best_score, best_move = score, i
        return best_move

    return 4 if 4 in empty else random.choice(empty)

# ================= 5. STYLES & SIMPLE UI HELPERS =================
STYLESHEET = """
QDialog { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2B843B, stop:1 #165122); }
QFrame#TopBar { background: #13461D; border-radius: 16px; border: 1px solid #2D7A3B; }
QFrame#CreamCard { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #FFFDF5, stop:1 #F5E9CE); border-radius: 20px; border: 2px solid #DECAA0; border-bottom: 5px solid #C2AD80; }
QFrame#ScorePill { background: #FAF2DE; border-radius: 18px; border: 1px solid #DECFA9; border-bottom: 4px solid #C2AD80; }
QFrame#StatBox { background: #FFFFFF; border-radius: 12px; border: 1px solid #E5D7B8; }
QPushButton#ModeBtn { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #FFFDF8, stop:1 #EFE3C6); color: #1B4223; border-radius: 16px; border: 1px solid #D8C59B; border-bottom: 5px solid #BBA679; font-size: 16px; font-weight: bold; padding: 14px 18px; }
QPushButton#ModeBtn:hover { background: #FFFFFF; border: 1px solid #E2C675; border-bottom: 5px solid #C7A95A; }
QPushButton#NavBtn { background: #F5ECD6; color: #1B4223; border-radius: 13px; border: 1px solid #D5C6A3; border-bottom: 3px solid #B5A47E; font-size: 13px; font-weight: bold; padding: 7px 14px; }
QPushButton#NavBtn:hover { background: #FFFFFF; }
QPushButton#PowerBtn { background: #FAF3E3; color: #1F3D24; border-radius: 12px; border: 1px solid #D7C7A3; border-bottom: 3px solid #BFA97E; font-size: 12px; font-weight: bold; padding: 10px 8px; }
QPushButton#PowerBtn:hover { background: #FFFFFF; border: 1px solid #2B843B; }
QPushButton#RedBtn { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #F24C4E, stop:1 #C92A2C); color: white; border-radius: 12px; border-bottom: 4px solid #9E1F21; font-size: 13px; font-weight: bold; padding: 9px 22px; }
QPushButton#RedBtn:hover { background: #FF5B5D; }
QProgressBar#TimerBar { background: #E2D5B5; border-radius: 5px; height: 10px; }
QProgressBar#TimerBar::chunk { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #F59E0B, stop:1 #FCD34D); border-radius: 5px; }
"""

TILE_FONT = "font-family: 'Arial Rounded MT Bold','Segoe UI',Arial; font-size: 48px; font-weight: 900; border-radius: 14px;"
TILE_STYLES = {
    "filled": f"QPushButton {{ background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #FFFDF8,stop:1 #F3E7C9); color: #26292B; border: 1px solid #E2D3B0; border-bottom: 4px solid #CBB991; {TILE_FONT} }}",
    "win":    f"QPushButton {{ background: #FFE066; color: #1B4223; border: 2px solid #D99B00; {TILE_FONT} }}",
    "hint":   f"QPushButton {{ background: #F4E9CC; color: #1B4223; border: 3px solid #2A9D8F; {TILE_FONT} }}",
    "empty":  f"QPushButton {{ background: #E6DAB8; color: #26292B; border: 1px solid #CEBD94; border-top: 3px solid #C4B186; {TILE_FONT} }} QPushButton:hover {{ background: #F2E7CA; border: 2px solid #2D8A3E; }}"
}

def make_btn(text, obj_name=None, fn=None, css=None):
    """Create a clickable button with hand cursor and optional style/callback."""
    b = QPushButton(text)
    if obj_name: b.setObjectName(obj_name)
    if css: b.setStyleSheet(css)
    b.setCursor(Qt.CursorShape.PointingHandCursor)
    if fn: b.clicked.connect(fn)
    return b

def make_lbl(text, css="", center=True, wrap=False):
    """Create a styled label cleanly in one line."""
    lbl = QLabel(text)
    if center: lbl.setAlignment(Qt.AlignmentFlag.AlignCenter)
    if css: lbl.setStyleSheet(css)
    if wrap: lbl.setWordWrap(True)
    return lbl

def make_card(pad=16, space=12):
    """Create a CreamCard frame with a ready-to-use vertical layout."""
    card = QFrame(objectName="CreamCard")
    lay = QVBoxLayout(card)
    lay.setContentsMargins(pad, pad, pad, pad)
    lay.setSpacing(space)
    return card, lay

def clear_layout(layout):
    """Safely remove all widgets and nested layouts from a screen."""
    while layout.count():
        item = layout.takeAt(0)
        if item.widget() is not None: item.widget().deleteLater()
        elif item.layout() is not None: clear_layout(item.layout())

# ================= 6. CUSTOM GOLDEN BANNER =================
class GameBanner(QWidget):
    """Custom-painted golden Tic Tac Toe Evolved banner sized for laptop screens."""
    def __init__(self):
        super().__init__()
        self.setMinimumSize(360, 260)

    def paintEvent(self, event):
        p = QPainter(self)
        p.setRenderHint(QPainter.RenderHint.Antialiasing)
        cx, cy = self.width() / 2, self.height() / 2 - 18

        # Golden frame + starry navy 3x3 mini-board
        box = QRectF(cx - 94, cy - 88, 188, 174)
        gold = QLinearGradient(box.left(), box.top(), box.right(), box.bottom())
        for pos, col in ((0, "#FFE27A"), (0.5, "#D99B16"), (1, "#F8D15B")):
            gold.setColorAt(pos, QColor(col))
        p.setBrush(QBrush(QColor("#13294B")))
        p.setPen(QPen(QBrush(gold), 7))
        p.drawRoundedRect(box, 20, 20)

        # Inner golden 3x3 grid lines
        p.setPen(QPen(QColor("#F4C84A"), 3))
        cw, ch = box.width() / 3, box.height() / 3
        for k in (1, 2):
            p.drawLine(int(box.left() + cw * k), int(box.top() + 7), int(box.left() + cw * k), int(box.bottom() - 7))
            p.drawLine(int(box.left() + 7), int(box.top() + ch * k), int(box.right() - 7), int(box.top() + ch * k))

        # Glowing blue O's and green X's
        for r, c, m in ((0,0,"O"), (0,1,"O"), (0,2,"X"), (1,1,"O"), (1,2,"O"), (2,0,"X"), (2,1,"X"), (2,2,"O")):
            x, y = box.left() + c * cw + cw / 2, box.top() + r * ch + ch / 2
            if m == "O":
                p.setPen(QPen(QColor("#4FC3F7"), 4))
                p.setBrush(Qt.BrushStyle.NoBrush)
                p.drawEllipse(QRectF(x - 15, y - 15, 30, 30))
            else:
                p.setPen(QPen(QColor("#69F0AE"), 4))
                p.drawLine(int(x - 13), int(y - 13), int(x + 13), int(y + 13))
                p.drawLine(int(x + 13), int(y - 13), int(x - 13), int(y + 13))

        # Red diagonal winning line + 5 gem dots
        for col, w in (("#FF3B5C", 5), ("#FFD6DF", 2)):
            p.setPen(QPen(QColor(col), w))
            p.drawLine(int(box.left() + 16), int(box.top() + 16), int(box.right() - 16), int(box.bottom() - 16))
        for i, col in enumerate(("#4FC3F7", "#69F0AE", "#BA68C8", "#FF5252", "#4FC3F7")):
            p.setBrush(QColor(col))
            p.setPen(QPen(QColor("#FFE082"), 1.5))
            p.drawEllipse(QRectF(cx - 50 + i * 23, box.bottom() + 26, 11, 11))

        # Golden title ribbon + shadowed title text
        rib = QRectF(cx - 165, box.bottom() - 24, 330, 48)
        rgrad = QLinearGradient(rib.left(), rib.top(), rib.left(), rib.bottom())
        for pos, col in ((0, "#FFE07D"), (0.5, "#D99B1A"), (1, "#9E6B0C")):
            rgrad.setColorAt(pos, QColor(col))
        p.setBrush(rgrad)
        p.setPen(QPen(QColor("#6E4705"), 2.5))
        p.drawRoundedRect(rib, 13, 13)
        p.setFont(QFont("Arial", 17, QFont.Weight.Black))
        p.setPen(QColor("#4E2F03"))
        p.drawText(rib.translated(1, 2), Qt.AlignmentFlag.AlignCenter, "Tic Tac Toe Evolved")
        p.setPen(QColor("#FFF8DC"))
        p.drawText(rib, Qt.AlignmentFlag.AlignCenter, "Tic Tac Toe Evolved")
        p.end()

# ================= 7. MAIN WINDOW & NAVIGATION =================
class TicTacToeApp(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Tic Tac Toe Evolved")
        self.resize(940, 560)          # Opens at laptop widescreen size first
        self.setMinimumSize(860, 520)  # Dynamic resize/maximize without squishing UI
        self.setStyleSheet(STYLESHEET)

        # Saved data + live game state variables
        self.data = load_data()
        self.is_mp, self.turn, self.game_over, self.power_mode = False, "X", False, None
        self.p1_score, self.p2_score = 0, 0
        self.board, self.history, self.btns = [""] * 9, [], []
        self.flash_cells, self.flash_step = [], 0

        # Four PyQt6 timers: turn countdown, AI delay, win flash, popup delay
        self.turn_timer = QTimer(self, timeout=self.tick_timer)
        self.ai_timer = QTimer(self, singleShot=True, timeout=self.run_ai)
        self.flash_timer = QTimer(self, timeout=self.step_flash)
        self.popup_timer = QTimer(self, singleShot=True)

        # Main Window Layout: Top Bar + 4 Stacked Pages + Bottom Navigation
        central = QWidget()
        self.setCentralWidget(central)
        main_lay = QVBoxLayout(central)
        main_lay.setContentsMargins(20, 12, 20, 12)
        main_lay.setSpacing(10)

        self.build_top_bar(main_lay)
        self.pages = QStackedWidget()
        main_lay.addWidget(self.pages, 1)
        self.build_bottom_nav(main_lay)

        self.menu_page, self.game_page, self.profile_page, self.settings_page = (QWidget() for _ in range(4))
        for pg in (self.menu_page, self.game_page, self.profile_page, self.settings_page):
            QVBoxLayout(pg)
            self.pages.addWidget(pg)
        self.show_menu()

    def paintEvent(self, event):
        """Draw felt-green gradient background with faint mini-grids across the laptop window."""
        p = QPainter(self)
        p.setRenderHint(QPainter.RenderHint.Antialiasing)
        grad = QLinearGradient(0, 0, 0, self.height())
        for pos, col in ((0, "#2D8A3E"), (0.5, "#227031"), (1, "#175323")):
            grad.setColorAt(pos, QColor(col))
        p.fillRect(self.rect(), grad)

        p.setPen(QPen(QColor(255, 255, 255, 24), 2))
        w, h = self.width(), self.height()
        for rx, ry in ((0.03, 0.15), (0.47, 0.14), (0.88, 0.16), (0.04, 0.73), (0.48, 0.76), (0.89, 0.72)):
            gx, gy = int(w * rx), int(h * ry)
            for d in (22, 44):
                p.drawLine(gx + d, gy, gx + d, gy + 66)
                p.drawLine(gx, gy + d, gx + 66, gy + d)
            p.drawEllipse(gx + 4, gy + 4, 14, 14)
            p.drawLine(gx + 49, gy + 49, gx + 61, gy + 61)
            p.drawLine(gx + 61, gy + 49, gx + 49, gy + 61)
        p.end()

    def build_top_bar(self, parent_lay):
        """Build persistent top bar with Stars, Gifts, Hints, and Settings button."""
        bar = QFrame(objectName="TopBar")
        bar.setFixedHeight(48)
        lay = QHBoxLayout(bar)
        lay.setContentsMargins(14, 4, 12, 4)
        pill = "font-weight: bold; background: #0D3314; border-radius: 12px; padding: 4px 12px;"
        self.star_lbl = make_lbl("", f"color: #FFD54F; font-size: 14px; {pill}", center=False)
        self.gift_lbl = make_lbl("", f"color: #FFFFFF; font-size: 13px; {pill}", center=False)
        lay.addWidget(self.star_lbl)
        lay.addWidget(self.gift_lbl)
        lay.addStretch()
        lay.addWidget(make_btn("⚙ Settings", "NavBtn", self.show_settings))
        parent_lay.addWidget(bar)

    def build_bottom_nav(self, parent_lay):
        """Build persistent bottom navigation row."""
        row = QHBoxLayout()
        row.setSpacing(12)
        for txt, fn in (("🏠 Menu", self.show_menu), ("👤 Profile", self.show_profile), ("⚙ Settings", self.show_settings)):
            row.addWidget(make_btn(txt, "NavBtn", fn))
        parent_lay.addLayout(row)

    def refresh_top_bar(self):
        self.star_lbl.setText(f"★ {self.data['stars']}")
        self.gift_lbl.setText(f"🎁 {self.data['gifts']}/5  •  💡 {self.data['hints']}")

    def reset_page(self, page):
        """Stop all timers, clear old widgets, and switch cleanly to the target page."""
        for t in (self.turn_timer, self.ai_timer, self.flash_timer, self.popup_timer):
            t.stop()
        clear_layout(page.layout())
        self.refresh_top_bar()
        self.pages.setCurrentWidget(page)
        return page.layout()

    # ================= 8. MENU, PROFILE & SETTINGS SCREENS =================
    def show_menu(self):
        """Widescreen Menu: Golden Banner (left) + Game Mode Card (right)."""
        outer = self.reset_page(self.menu_page)
        row = QHBoxLayout()
        row.setSpacing(24)
        row.addWidget(GameBanner(), 5)

        card, clay = make_card(pad=24, space=14)
        clay.addWidget(make_lbl("Choose Game Mode", "color: #1B4223; font-size: 20px; font-weight: 900;"))
        clay.addWidget(make_lbl(f"Computer Difficulty: {self.data['difficulty']}", "color: #4D6350; font-size: 13px; font-weight: bold;"))
        clay.addWidget(make_btn("🤖   Play vs Computer", "ModeBtn", lambda: self.start_game(False)))
        clay.addWidget(make_btn("👥   2 Players  (Multiplayer)", "ModeBtn", lambda: self.start_game(True)))
        clay.addStretch()
        clay.addWidget(make_btn("✕  Exit Game", "RedBtn", self.close), alignment=Qt.AlignmentFlag.AlignCenter)

        row.addWidget(card, 5)
        outer.addLayout(row)

    def show_profile(self):
        """Widescreen Profile: 4 Stat Boxes on top, Gems on left, Recent Matches on right."""
        outer = self.reset_page(self.profile_page)
        card, lay = make_card(pad=18, space=12)

        hdr = QHBoxLayout()
        hdr.addWidget(make_btn("← Back", "NavBtn", self.show_menu))
        hdr.addWidget(make_lbl("Profile & Score History", "color: #1B4223; font-size: 20px; font-weight: 900;"), 1)
        hdr.addWidget(make_btn("Reset Stats", "RedBtn", self.reset_stats))
        lay.addLayout(hdr)

        # Computer-mode stats row
        srow = QHBoxLayout()
        for name, val in (("PLAYED", self.data["games"]), ("WINS", self.data["wins"]),
                          ("DRAWS", self.data["draws"]), ("BEST STREAK", self.data["best_streak"])):
            box = QFrame(objectName="StatBox")
            blay = QVBoxLayout(box)
            blay.addWidget(make_lbl(name, "color: #6B7C6E; font-size: 10px; font-weight: bold;"))
            blay.addWidget(make_lbl(str(val), "color: #1B4223; font-size: 22px; font-weight: 900;"))
            srow.addWidget(box)
        lay.addLayout(srow)

        # Two-column body: Win Rate + 24 Gems (left) and Recent Matches (right)
        body = QHBoxLayout()
        body.setSpacing(18)

        left = QVBoxLayout()
        games = self.data["games"]
        win_pct = (self.data["wins"] / games * 100) if games > 0 else 0.0
        left.addWidget(make_lbl(f"Win Rate: {win_pct:.1f}%  •  Gems: {self.data['gems']}/24  •  ★ {self.data['stars']}", "color: #1B4223; font-size: 13px; font-weight: bold;"))
        ggrid = QGridLayout()
        for i in range(24):
            col = "#2196F3" if i < self.data["gems"] else "#C8C2B4"
            ggrid.addWidget(make_lbl("◆", f"color: {col}; font-size: 18px;"), i // 8, i % 8)
        left.addLayout(ggrid)
        body.addLayout(left, 5)

        hist = self.data["history"][-6:][::-1] or ["No matches played yet."]
        hbox = make_lbl("Recent Matches:\n\n" + "\n".join(f"• {h}" for h in hist),
                        "background: #FFFFFF; color: #1B4223; border-radius: 12px; padding: 12px; font-size: 12px; border: 1px solid #E5D7B8;",
                        center=False, wrap=True)
        hbox.setAlignment(Qt.AlignmentFlag.AlignTop | Qt.AlignmentFlag.AlignLeft)
        body.addWidget(hbox, 5)

        lay.addLayout(body, 1)
        outer.addWidget(card)

    def reset_stats(self):
        """Confirm with QMessageBox before resetting saved stats and history."""
        reply = QMessageBox.question(self, "Reset Statistics", "Are you sure you want to reset all saved stats and history?",
                                     QMessageBox.StandardButton.Yes | QMessageBox.StandardButton.No)
        if reply != QMessageBox.StandardButton.Yes: return
        self.data.update({"games": 0, "wins": 0, "draws": 0, "streak": 0, "best_streak": 0,
                          "stars": 25, "hints": 2, "gifts": 0, "gems": 0, "history": []})
        self.p1_score = self.p2_score = 0
        save_data(self.data)
        self.show_profile()

    def show_settings(self):
        """Widescreen Settings: Difficulty & Timer (left) + Rewards Info & Return (right)."""
        outer = self.reset_page(self.settings_page)
        card, lay = make_card(pad=18, space=14)

        hdr = QHBoxLayout()
        hdr.addWidget(make_btn("← Back", "NavBtn", self.show_menu))
        hdr.addWidget(make_lbl("Settings", "color: #1B4223; font-size: 20px; font-weight: 900;"), 1)
        lay.addLayout(hdr)

        body = QHBoxLayout()
        body.setSpacing(20)

        # Left column: Difficulty, Timer toggle, Profile button
        left = QVBoxLayout()
        left.setSpacing(12)
        left.addWidget(make_lbl("Computer Difficulty", "color: #5C6F5E; font-size: 13px; font-weight: bold;", center=False))
        drow = QHBoxLayout()
        for d in VALID_DIFFS:
            on = self.data["difficulty"] == d
            css = f"background: {'#2B843B' if on else '#E6DAB8'}; color: {'#FFFFFF' if on else '#1B4223'}; border-radius: 12px; font-weight: bold; padding: 11px;"
            drow.addWidget(make_btn(d, fn=lambda _, x=d: self.set_opt("difficulty", x), css=css))
        left.addLayout(drow)

        t_on = self.data["timer_on"]
        t_css = f"background: {'#2B843B' if t_on else '#E6DAB8'}; color: {'#FFFFFF' if t_on else '#1B4223'}; border-radius: 12px; font-size: 13px; font-weight: bold; padding: 11px;"
        left.addWidget(make_btn(f"Turn Timer:  {'ON' if t_on else 'OFF'}", fn=lambda: self.set_opt("timer_on", not t_on), css=t_css))
        left.addWidget(make_btn("👤  View Profile & Score History", "ModeBtn", self.show_profile))
        left.addStretch()
        body.addLayout(left, 5)

        # Right column: Rewards info box + Return to Main Menu
        right = QVBoxLayout()
        right.setSpacing(12)
        info_txt = ("★ Score & 🎁 Gifts (Computer Mode):\n\n"
                    "• Win a match: +10 ★ Score & +1 Gift (1/5 → 5/5).\n"
                    "• Reach 5/5 Gifts: +2 Free Hints & +25 ★ bonus!\n"
                    "• Earn 1 Gem per win (up to 24 Gems).\n"
                    "• Use Hints or Remove (10 ★) anytime on your turn.")
        right.addWidget(make_lbl(info_txt, "background: #FFFFFF; color: #364F3A; border-radius: 12px; padding: 14px; font-size: 12px; border: 1px solid #E6DAC0;", center=False, wrap=True))
        right.addStretch()
        right.addWidget(make_btn("←  Return to Main Menu", "ModeBtn", self.show_menu))
        body.addLayout(right, 5)

        lay.addLayout(body, 1)
        outer.addWidget(card)

    def set_opt(self, key, val):
        self.data[key] = val
        save_data(self.data)
        self.show_settings()

    # ================= 9. GAMEPLAY, TIMERS & RESULT POPUP =================
    def start_game(self, mp):
        """Widescreen Gameplay: 3x3 Board (left) + Scoreboard, Timer & Power-Ups (right)."""
        outer = self.reset_page(self.game_page)
        if mp != self.is_mp: self.p1_score = self.p2_score = 0
        self.is_mp, self.turn, self.game_over, self.power_mode = mp, "X", False, None
        self.board, self.history, self.btns = [""] * 9, [], []

        row = QHBoxLayout()
        row.setSpacing(20)

        # Left column: 3x3 Board inside CreamCard
        board_card = QFrame(objectName="CreamCard")
        bgrid = QGridLayout(board_card)
        bgrid.setContentsMargins(14, 14, 14, 14)
        bgrid.setSpacing(10)
        for i in range(9):
            btn = make_btn("", fn=lambda _, idx=i: self.on_click(idx))
            btn.setFixedSize(116, 116)
            bgrid.addWidget(btn, i // 3, i % 3)
            self.btns.append(btn)
        row.addWidget(board_card, alignment=Qt.AlignmentFlag.AlignCenter)

        # Right column: Score Pill + Status + Timer + 2x2 Power-Up Buttons
        side = QVBoxLayout()
        side.setSpacing(12)

        pill = QFrame(objectName="ScorePill")
        pill.setFixedHeight(74)
        play = QHBoxLayout(pill)
        self.p1_orb, self.p2_orb = QLabel(), QLabel()
        self.p1_orb.setFixedSize(22, 22)
        self.p2_orb.setFixedSize(22, 22)
        self.p1_info, self.p2_info = make_lbl(""), make_lbl("")
        self.score_lbl = make_lbl("", "color: #1B4223; font-size: 22px; font-weight: 900;")
        for w, st in ((self.p1_orb, 0), (self.p1_info, 1), (self.score_lbl, 0), (self.p2_info, 1), (self.p2_orb, 0)):
            play.addWidget(w, st)
        side.addWidget(pill)

        self.status_lbl = make_lbl("Player X's turn!" if mp else "Your turn!", "color: #FFFDF5; font-size: 14px; font-weight: bold;")
        side.addWidget(self.status_lbl)

        dock, dlay = make_card(pad=14, space=12)
        dlay.addWidget(make_lbl("Turn Timer & Power-Ups", "color: #1B4223; font-size: 13px; font-weight: bold;"))
        self.timer_bar = QProgressBar(objectName="TimerBar", textVisible=False)
        self.timer_bar.setRange(0, 100)
        dlay.addWidget(self.timer_bar)

        pgrid = QGridLayout()
        pgrid.setSpacing(10)
        self.hint_btn = make_btn("", "PowerBtn", self.use_hint)
        p_btns = (
            make_btn("✕ Remove Piece\n(10 ★)", "PowerBtn", self.use_remove),
            make_btn("↶ Step Back\n(Undo)", "PowerBtn", self.step_back),
            self.hint_btn,
            make_btn("↻ New Game\n(Restart)", "PowerBtn", lambda: self.start_game(self.is_mp))
        )
        for idx, b in enumerate(p_btns):
            pgrid.addWidget(b, idx // 2, idx % 2)
        dlay.addLayout(pgrid)
        side.addWidget(dock, 1)

        row.addLayout(side, 1)
        outer.addLayout(row)
        self.refresh_board()
        self.start_timer()

    def refresh_board(self):
        """Update top bar, scoreboard, active rings, hint label, and all 9 tiles."""
        self.refresh_top_bar()
        p1 = "PLAYER 1" if self.is_mp else "YOU"
        p2 = "PLAYER 2" if self.is_mp else self.data["difficulty"].upper()
        d1 = "●" * min(self.p1_score, 6) + "○" * max(0, 6 - self.p1_score)
        d2 = "●" * min(self.p2_score, 6) + "○" * max(0, 6 - self.p2_score)
        self.p1_info.setText(f"<b style='color:#1B4223;font-size:12px;'>{p1}</b><br><span style='color:#2B843B;font-size:11px;'>{d1}</span>")
        self.p2_info.setText(f"<b style='color:#1B4223;font-size:12px;'>{p2}</b><br><span style='color:#D9383A;font-size:11px;'>{d2}</span>")
        self.score_lbl.setText(f"{self.p1_score}  <span style='color:#D9A404;font-size:14px;'>vs</span>  {self.p2_score}")

        g_ring = "border: 3px solid #1B4223;" if self.turn == "X" and not self.game_over else "border: 1px solid #88A88E;"
        r_ring = "border: 3px solid #9E1F21;" if self.turn == "O" and not self.game_over else "border: 1px solid #C89B9B;"
        self.p1_orb.setStyleSheet(f"border-radius: 11px; background: #2B843B; {g_ring}")
        self.p2_orb.setStyleSheet(f"border-radius: 11px; background: #D9383A; {r_ring}")
        self.hint_btn.setText(f"💡 Hint\n({self.data['hints']} free)" if self.data["hints"] > 0 else "💡 Hint\n(10 ★)")

        for i, v in enumerate(self.board):
            self.btns[i].setText(v)
            self.btns[i].setStyleSheet(TILE_STYLES["filled" if v else "empty"])

    def is_ai_turn(self):
        return (not self.is_mp) and (self.turn == "O")

    def start_timer(self):
        self.turn_timer.stop()
        self.timer_val = 100
        self.timer_bar.setValue(100)
        if self.data["timer_on"] and not self.game_over and not self.is_ai_turn():
            self.turn_timer.start(100)

    def tick_timer(self):
        if self.game_over or not self.data["timer_on"] or self.is_ai_turn():
            return self.turn_timer.stop()
        self.timer_val -= 1
        self.timer_bar.setValue(max(0, self.timer_val))
        if self.timer_val <= 0:
            self.history.append((self.board[:], self.turn))
            self.status_lbl.setText("Time up! Turn skipped.")
            self.switch_turn()

    def step_flash(self):
        if self.flash_step >= 4 or not self.game_over:
            return self.flash_timer.stop()
        state = "win" if self.flash_step % 2 == 0 else "filled"
        for idx in self.flash_cells:
            self.btns[idx].setStyleSheet(TILE_STYLES[state])
        self.flash_step += 1

    def on_click(self, idx):
        """Handle clicking a board tile (normal placement or Remove power-up)."""
        if self.game_over or self.is_ai_turn(): return
        if self.power_mode == "remove":
            if self.board[idx] == ("O" if self.turn == "X" else "X"):
                self.history.append((self.board[:], self.turn))
                self.board[idx], self.power_mode = "", None
                self.data["stars"] -= 10
                save_data(self.data)
                self.status_lbl.setText("Piece removed! Your turn.")
                self.refresh_board()
            return
        if self.board[idx] != "": return
        self.history.append((self.board[:], self.turn))
        self.place_mark(idx)

    def place_mark(self, idx):
        self.board[idx] = self.turn
        self.refresh_board()
        w, cells = check_winner(self.board)
        if w: return self.end_game(w, cells)
        if "" not in self.board: return self.end_game("Draw", [])
        self.switch_turn()

    def switch_turn(self):
        self.power_mode = None
        self.turn = "O" if self.turn == "X" else "X"
        self.refresh_board()
        self.start_timer()
        if self.is_ai_turn() and not self.game_over:
            self.status_lbl.setText(f"{self.data['difficulty']} is thinking...")
            self.ai_timer.start(350)
        else:
            self.status_lbl.setText(f"Player {self.turn}'s turn")

    def run_ai(self):
        if self.game_over or not self.is_ai_turn(): return
        self.power_mode = None
        idx = pick_ai_move(self.board, "O", "X", self.data["difficulty"])
        if idx is not None: self.place_mark(idx)

    def end_game(self, res, win_cells):
        """Update stats, save JSON, flash winning tiles, and show result popup."""
        self.game_over, self.power_mode = True, None
        self.turn_timer.stop()
        self.ai_timer.stop()
        tag = "2 Players" if self.is_mp else f"vs {self.data['difficulty']}"

        # Personal stats count only in Computer mode
        if not self.is_mp: self.data["games"] += 1

        if res == "X":
            self.p1_score += 1
            if self.is_mp:
                headline, subtext = "🎉 Player 1 Wins!", "Great match! Ready for another round?"
                self.data["history"].append(f"{tag} — P1 Win")
            else:
                self.data["wins"] += 1
                self.data["streak"] += 1
                self.data["best_streak"] = max(self.data["best_streak"], self.data["streak"])
                self.data["stars"] += 10
                self.data["gems"] = min(24, self.data["gems"] + 1)
                self.data["gifts"] += 1
                headline = "🎉 You Win!"
                if self.data["gifts"] >= 5:
                    self.data["gifts"], self.data["hints"], self.data["stars"] = 0, self.data["hints"] + 2, self.data["stars"] + 25
                    subtext = "🎁 Gift Opened! +2 Free Hints & +25 ★ Bonus (+35 ★ Total)!"
                    self.data["history"].append(f"{tag} — Win (+35 ★)")
                else:
                    subtext = f"+10 ★ Score  •  Gift: 🎁 {self.data['gifts']}/5"
                    self.data["history"].append(f"{tag} — Win (+10 ★)")
        elif res == "O":
            self.p2_score += 1
            if not self.is_mp: self.data["streak"] = 0
            headline = "🎉 Player 2 Wins!" if self.is_mp else f"🤖 {self.data['difficulty']} Wins!"
            subtext = "Great match! Want a rematch?"
            self.data["history"].append(f"{tag} — {'P2 Win' if self.is_mp else 'Loss'}")
        else:
            if not self.is_mp:
                self.data["draws"] += 1
                self.data["streak"] = 0
            headline, subtext = "🤝 It's a Draw!", "Closely matched! Play again?"
            self.data["history"].append(f"{tag} — Draw")

        self.data["history"] = self.data["history"][-10:]
        save_data(self.data)
        self.refresh_board()
        self.status_lbl.setText(headline)

        if win_cells:
            self.flash_cells, self.flash_step = win_cells, 0
            self.flash_timer.start(180)
        try: self.popup_timer.timeout.disconnect()
        except TypeError: pass
        self.popup_timer.timeout.connect(lambda: self.show_popup(headline, subtext))
        self.popup_timer.start(650)

    def show_popup(self, headline, subtext):
        """Show modal victory/draw dialog with Play Again, Menu, and Exit."""
        dlg = QDialog(self)
        dlg.setWindowTitle("Match Finished")
        dlg.setFixedSize(360, 240)
        dlg.setStyleSheet(STYLESHEET)
        card, lay = make_card(pad=18, space=10)
        lay.addWidget(make_lbl(headline, "color: #1B4223; font-size: 21px; font-weight: 900;"))
        lay.addWidget(make_lbl(subtext, "color: #4D6350; font-size: 13px; font-weight: bold;", wrap=True))
        lay.addWidget(make_btn("▶  Play Again", "ModeBtn", lambda: (dlg.accept(), self.start_game(self.is_mp))))

        row = QHBoxLayout()
        row.addWidget(make_btn("🏠 Menu", "NavBtn", lambda: (dlg.accept(), self.show_menu())))
        row.addWidget(make_btn("✕ Exit", "RedBtn", lambda: (dlg.accept(), self.close())))
        lay.addLayout(row)
        QVBoxLayout(dlg).addWidget(card)
        dlg.exec()

    # ================= 10. POWER-UPS =================
    def use_remove(self):
        """Spend 10 stars to erase one opponent piece on your turn."""
        if self.game_over or self.is_ai_turn(): return
        opp = "O" if self.turn == "X" else "X"
        if opp not in self.board: return self.status_lbl.setText("No opponent piece to remove!")
        if self.data["stars"] < 10: return self.status_lbl.setText("Need 10 ★ Score to remove a piece!")
        self.power_mode = "remove"
        self.status_lbl.setText("Click an opponent piece to remove it.")

    def step_back(self):
        """Undo last move (2-Player: 1 move; Computer mode: human + AI turn)."""
        if self.game_over or not self.history: return
        self.ai_timer.stop()
        self.board, self.turn = self.history.pop()
        self.power_mode = None
        self.refresh_board()
        self.start_timer()
        self.status_lbl.setText("Stepped back!")

    def use_hint(self):
        """Highlight the optimal Master Minimax move for either X or O."""
        if self.game_over or self.is_ai_turn(): return
        idx = pick_ai_move(self.board, self.turn, "O" if self.turn == "X" else "X", "Master")
        if idx is None: return
        if self.data["hints"] > 0: self.data["hints"] -= 1
        elif self.data["stars"] >= 10: self.data["stars"] -= 10
        else: return self.status_lbl.setText("No hints left! Win games to earn ★ & 🎁.")

        self.power_mode = None
        save_data(self.data)
        self.refresh_board()
        self.btns[idx].setStyleSheet(TILE_STYLES["hint"])
        self.status_lbl.setText("💡 Best move highlighted!")

# ================= 11. START APPLICATION =================
if __name__ == "__main__":
    app = QApplication(sys.argv)
    window = TicTacToeApp()
    window.show()
    sys.exit(app.exec())