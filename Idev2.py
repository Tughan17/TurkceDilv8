import tkinter as tk
from tkinter import scrolledtext, messagebox, filedialog
import subprocess
import threading
import os
import sys
import re

# --- TEMA VE RENK AYARLARI ---
C_BG = "#1e1e1e"
C_TEXT = "#d4d4d4"
C_KEYWORD = "#569cd6"
C_STRING = "#ce9178"
C_COMMENT = "#6a9955"
C_TERMINAL_BG = "#000000"
C_TERMINAL_FG = "#00ff00"

def get_exe_path():
    """
    TurkceDilv8.exe dosyasının yolunu döndürür.
    - PyInstaller ile paketlendiyse: geçici klasörden (sys._MEIPASS) okur
    - Normal Python olarak çalışıyorsa: bu .py dosyasının yanından okur
    """
    if getattr(sys, 'frozen', False):
        # PyInstaller ile derlendi
        base_dir = sys._MEIPASS
    else:
        # Normal Python ile çalışıyor
        base_dir = os.path.dirname(os.path.abspath(__file__))
    return os.path.join(base_dir, "TurkceDilv8.exe")


class ModernKardoIDE:
    def __init__(self, root):
        self.root = root
        self.root.title("TurkceDil v8 - Geliştirme Ortamı")
        self.root.geometry("1000x800")
        self.root.configure(bg=C_BG)

        self.current_file_path = None
        self.exe_path = get_exe_path()

        self.setup_ui()
        self.set_default_code()

    def setup_ui(self):
        # 1. Menü Çubuğu
        self.menubar = tk.Menu(self.root)
        self.file_menu = tk.Menu(self.menubar, tearoff=0)
        self.file_menu.add_command(label="Yeni", command=self.new_file)
        self.file_menu.add_command(label="Aç", command=self.open_file)
        self.file_menu.add_command(label="Kaydet", command=self.save_file)
        self.file_menu.add_command(label="Farklı Kaydet", command=self.save_as_file)
        self.file_menu.add_separator()
        self.file_menu.add_command(label="Çıkış", command=self.root.quit)
        self.menubar.add_cascade(label="Dosya", menu=self.file_menu)
        self.root.config(menu=self.menubar)

        # 2. Üst Araç Çubuğu
        self.toolbar = tk.Frame(self.root, bg="#2d2d2d", pady=5)
        self.toolbar.pack(side=tk.TOP, fill=tk.X)

        self.btn_run = tk.Button(
            self.toolbar, text="▶ KODU ÇALIŞTIR",
            command=self.run_code,
            bg="#2e7d32", fg="white",
            font=("Segoe UI", 10, "bold"),
            relief=tk.FLAT, padx=20, cursor="hand2"
        )
        self.btn_run.pack(side=tk.LEFT, padx=10)

        # Exe durumu göstergesi
        self.lbl_status = tk.Label(
            self.toolbar, text="", bg="#2d2d2d",
            fg="#aaaaaa", font=("Segoe UI", 9)
        )
        self.lbl_status.pack(side=tk.LEFT, padx=5)
        self._check_exe_status()

        # 3. Editör Alanı
        self.editor = scrolledtext.ScrolledText(
            self.root, bg=C_BG, fg=C_TEXT,
            insertbackground="white", font=("Consolas", 12),
            undo=True, bd=0, highlightthickness=0
        )
        self.editor.pack(expand=True, fill="both", padx=10, pady=5)

        self.editor.tag_configure("keyword", foreground=C_KEYWORD)
        self.editor.tag_configure("string", foreground=C_STRING)
        self.editor.tag_configure("comment", foreground=C_COMMENT)
        self.editor.bind("<KeyRelease>", self.highlight_syntax)

        # 4. Terminal Paneli
        tk.Label(
            self.root, text="Terminal / Çıktı Ekranı",
            bg="#333", fg="white",
            font=("Segoe UI", 9, "bold"),
            anchor="w", padx=10
        ).pack(fill=tk.X)

        self.terminal = scrolledtext.ScrolledText(
            self.root, height=12,
            bg=C_TERMINAL_BG, fg=C_TERMINAL_FG,
            font=("Consolas", 11),
            state='disabled', bd=0
        )
        self.terminal.pack(fill="x", padx=10, pady=(0, 10))

    def _check_exe_status(self):
        """Yorumlayıcı exe'nin varlığını kontrol eder ve durum gösterir."""
        if os.path.exists(self.exe_path):
            self.lbl_status.config(
                text="✔ Yorumlayıcı hazır",
                fg="#4caf50"
            )
        else:
            self.lbl_status.config(
                text="✘ TurkceDilv8.exe bulunamadı!",
                fg="#f44336"
            )

    def set_default_code(self):
        ornek = """// TurkceDil v8 Örnek Senaryo
tamsayi x = 45
tamsayi y = 15
tamsayi sonuc = x + y

yazdir "Hesaplama Baslatildi..."
yazdir "Toplam Degeri:"
yazdir sonuc

eger sonuc > 50
    yazdir "Durum: Sayi 50'den buyuk."
degilse
    yazdir "Durum: Sayi 50 veya daha kucuk."
bitir

calistir"""
        self.editor.insert("1.0", ornek)
        self.highlight_syntax()

    # --- DOSYA İŞLEMLERİ ---
    def new_file(self):
        self.editor.delete("1.0", tk.END)
        self.current_file_path = None
        self.root.title("TurkceDil v8 - Yeni Dosya")

    def open_file(self):
        path = filedialog.askopenfilename(
            filetypes=[("TurkceDil Dosyaları", "*.txt"), ("Tüm Dosyalar", "*.*")]
        )
        if path:
            with open(path, "r", encoding="utf-8") as f:
                self.editor.delete("1.0", tk.END)
                self.editor.insert(tk.END, f.read())
            self.current_file_path = path
            self.root.title(f"TurkceDil v8 - {os.path.basename(path)}")
            self.highlight_syntax()

    def save_file(self):
        if self.current_file_path:
            with open(self.current_file_path, "w", encoding="utf-8") as f:
                f.write(self.editor.get("1.0", tk.END))
        else:
            self.save_as_file()

    def save_as_file(self):
        path = filedialog.asksaveasfilename(
            defaultextension=".txt",
            filetypes=[("TurkceDil Dosyaları", "*.txt"), ("Tüm Dosyalar", "*.*")]
        )
        if path:
            with open(path, "w", encoding="utf-8") as f:
                f.write(self.editor.get("1.0", tk.END))
            self.current_file_path = path
            self.root.title(f"TurkceDil v8 - {os.path.basename(path)}")

    # --- SÖZ DİZİMİ VURGULAMA ---
    def highlight_syntax(self, event=None):
        for tag in ["keyword", "string", "comment"]:
            self.editor.tag_remove(tag, "1.0", tk.END)
        text = self.editor.get("1.0", tk.END)
        keywords = r"\b(tamsayi|metin|yazdir|oku|eger|degilse|dongu|bitir|calistir|dondur|yap|fdondur)\b"
        for m in re.finditer(keywords, text):
            self.editor.tag_add("keyword", f"1.0+{m.start()}c", f"1.0+{m.end()}c")
        for m in re.finditer(r'"[^"\\]*(?:\\.[^"\\]*)*"', text):
            self.editor.tag_add("string", f"1.0+{m.start()}c", f"1.0+{m.end()}c")
        for m in re.finditer(r'//.*', text):
            self.editor.tag_add("comment", f"1.0+{m.start()}c", f"1.0+{m.end()}c")

    # --- KOD ÇALIŞTIRMA ---
    def run_code(self):
        # Exe kontrolü
        if not os.path.exists(self.exe_path):
            messagebox.showerror(
                "Hata",
                f"TurkceDilv8.exe bulunamadı!\n\nBeklenen konum:\n{self.exe_path}\n\n"
                "Lütfen TurkceDilv8.exe dosyasını bu programın yanına koyun."
            )
            return

        content = self.editor.get("1.0", tk.END)

        # Geçici dosyayı exe'nin yanına yaz
        temp_dir = os.path.dirname(self.exe_path) if not getattr(sys, 'frozen', False) else os.path.dirname(sys.executable)
        temp_file = os.path.join(temp_dir, "temp_script.txt")

        # Terminali temizle
        self.terminal.configure(state='normal')
        self.terminal.delete("1.0", tk.END)
        self.terminal.configure(state='disabled')

        try:
            with open(temp_file, "w", encoding="utf-8") as f:
                f.write(content)
        except Exception as e:
            messagebox.showerror("Hata", f"Geçici dosya oluşturulamadı:\n{e}")
            return

        def execute():
            try:
                process = subprocess.Popen(
                    [self.exe_path, temp_file],
                    stdout=subprocess.PIPE,
                    stderr=subprocess.PIPE,
                    text=True,
                    shell=False,
                    encoding="utf-8",
                    errors="replace"
                )
                stdout, stderr = process.communicate(timeout=30)
                self.terminal.configure(state='normal')
                if stdout:
                    self.terminal.insert(tk.END, stdout)
                if stderr:
                    self.terminal.insert(tk.END, f"\n[HATA]: {stderr}")
                if not stdout and not stderr:
                    self.terminal.insert(tk.END, "[Program tamamlandı, çıktı yok]\n")
                self.terminal.configure(state='disabled')
                self.terminal.see(tk.END)
            except subprocess.TimeoutExpired:
                process.kill()
                self.terminal.configure(state='normal')
                self.terminal.insert(tk.END, "\n[HATA]: Program 30 saniye içinde tamamlanamadı, sonlandırıldı.\n")
                self.terminal.configure(state='disabled')
            except Exception as e:
                messagebox.showerror("Hata", f"EXE çalıştırılamadı:\n{e}")

        threading.Thread(target=execute, daemon=True).start()


if __name__ == "__main__":
    root = tk.Tk()
    app = ModernKardoIDE(root)
    root.mainloop()