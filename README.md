<div align="center">

```
     ✦  m i n i m a l   d u s k  ✦
```

<h1>🌌 DIAVALGA — dwm & st</h1>

<p>
  <i>setup suckless bernuansa ungu kosmik yang bersih, ringan, dan penuh karakter untuk Arch Linux</i>
</p>

<p>
  <img src="https://img.shields.io/badge/WM-dwm%206.8-7b2cbf?style=for-the-badge&labelColor=1e1233&logo=dwm&logoColor=f0e6ff" alt="dwm 6.8">
  <img src="https://img.shields.io/badge/Terminal-st%200.9.3-9d4edd?style=for-the-badge&labelColor=1e1233&logo=gnometerminal&logoColor=f0e6ff" alt="st 0.9.3">
  <img src="https://img.shields.io/badge/Compositor-picom-7b2cbf?style=for-the-badge&labelColor=1e1233" alt="picom">
  <img src="https://img.shields.io/badge/Launcher-rofi-9d4edd?style=for-the-badge&labelColor=1e1233" alt="rofi">
  <img src="https://img.shields.io/badge/OS-Arch%20Linux-7b2cbf?style=for-the-badge&labelColor=1e1233&logo=archlinux&logoColor=f0e6ff" alt="Arch Linux">
</p>

<br>

<img src="screenshots/Desktop.png" alt="DIAVALGA Desktop Showcase" width="95%">

<br><br>

<sub>
  <b>Floating Pill Bar</b> · <b>Status2d Modules</b> (CPU · RAM · Battery · Clock) · <b>Transparent st</b> · <b>Cosmic Purple Aesthetic</b>
</sub>

</div>

<br>

---

## ◈ showcase & sorotan tampilan

Tampilan desktop ini memadukan **bar melayang transparan** di bagian atas dengan latar belakang **black hole ungu kosmik** bertipografi kaca cair **DIAVALGA**:

- **Floating Pill Bar** — bar terpisah dari tepi layar (`vertpad = 10`, `sidepad = 12`) dengan latar transparan penuh (`baralpha = 0x00`) sehingga menyatu langsung dengan wallpaper.
- **9 Workspace Pill** — ikon Nerd Font (`󰆍` `󰖟` `` `󰉋` `󰎆` `󰭹` `󰕧` `󰒓` `󰄛`) berbentuk kapsul (*pill*) dengan penanda tag aktif berwarna ungu terang (`#7b2cbf`) dan tag pasif ungu gelap (`#1e1233`).
- **Status2d Pill Modules** — sisi kanan bar menampilkan modul status bergaya *pill* untuk **CPU**, **RAM**, **Baterai**, serta **Hari, Tanggal & Jam** secara *real-time*.
- **Clean Tiling & Gaps** — jendela tertata rapi dengan celah `gappx = 10` dan border ungu menyala (`#9d4edd`) pada jendela aktif.
- **Semi-Transparent `st`** — terminal `st` dengan `alpha = 0.85`, palet ungu gelap `#1a1523`, font `JetBrainsMono Nerd Font Mono`, serta dukungan *scrollback* mouse & keyboard.

---

## ◈ detail sistem

| Komponen | Paket / Konfigurasi | Keterangan |
| :--- | :--- | :--- |
| **OS** | Arch Linux | *base* minimalis dengan `startx` |
| **Window Manager** | `dwm` `6.8` | Pill bar, alpha, status2d, fullgaps |
| **Terminal** | `st` `0.9.3` | Alpha `0.85`, scrollback + mouse |
| **Compositor** | `picom` | Efek transparansi bar & terminal |
| **App Launcher** | `rofi` | `drun`, `window` switcher, `powermenu.sh` |
| **Clipboard** | `clipmenu` / `clipmenud` | Riwayat clipboard terintegrasi `rofi` |
| **File Manager** | `pcmanfm` | Ringan & cepat |
| **Wallpaper** | `feh` | Dimuat via `~/.fehbg` |
| **Font** | `JetBrainsMono Nerd Font` | + `Noto Color Emoji` |
| **Utilitas** | `scrot` · `xclip` · `wpctl` · `brightnessctl` · `xrandr` | Screenshot, audio, kecerahan, monitor |

---

## ◈ palet warna

| Preview | Hex | Variabel | Peran |
| :---: | :---: | :--- | :--- |
| ![](https://img.shields.io/badge/-%20%20%20%20-000000?style=flat-square) | `#000000` | `col_base` | Latar bar (`baralpha = 0x00`, transparan penuh) |
| ![](https://img.shields.io/badge/-%20%20%20%20-1a1523?style=flat-square) | `#1a1523` | `defaultbg` | Latar terminal `st` (`alpha = 0.85`) |
| ![](https://img.shields.io/badge/-%20%20%20%20-1e1233?style=flat-square) | `#1e1233` | `col_pill` | Latar blok *pill* tidak aktif |
| ![](https://img.shields.io/badge/-%20%20%20%20-2a1a47?style=flat-square) | `#2a1a47` | `col_surface` | Border tidak aktif & *pill* judul jendela |
| ![](https://img.shields.io/badge/-%20%20%20%20-a896c9?style=flat-square) | `#a896c9` | `col_text` | Teks & ikon tag tidak aktif |
| ![](https://img.shields.io/badge/-%20%20%20%20-7b2cbf?style=flat-square) | `#7b2cbf` | `col_purple` | Latar tag aktif |
| ![](https://img.shields.io/badge/-%20%20%20%20-9d4edd?style=flat-square) | `#9d4edd` | `col_accent` | Border jendela aktif |
| ![](https://img.shields.io/badge/-%20%20%20%20-f0e6ff?style=flat-square) | `#f0e6ff` | `col_bright` | Teks & ikon aktif |

---

## ◈ patch & kustomisasi

<details>
<summary><b>dwm 6.8</b> — <i>bar pill transparan, gaps, dan status2d</i></summary>

- **Pill Bar (`drawpill`, `pill_gap = 6`)** — merender tag, simbol layout, dan judul jendela dalam bentuk *pill* melengkung dengan glyph Powerline/Nerd Font.
- **Bar Padding (`vertpad = 10`, `sidepad = 12`)** — memberi jarak mengambang dari tepi atas, kiri, dan kanan layar.
- **Alpha / Transparansi (`xinitvisual`, `-lXrender`)** — mendukung latar bar transparan penuh lewat ARGB visual.
- **Status2d (`drawstatusbar`)** — mendukung kode format `^...^` pada `stext` untuk pewarnaan modul status di kanan bar.
- **Fullgaps (`gappx = 10`)** — jarak antar jendela dan tepi layar pada mode *tile*.

</details>

<details>
<summary><b>st 0.9.3</b> — <i>transparansi, scrollback, dan zoom</i></summary>

- **Alpha (`alpha = 0.85`)** — latar belakang terminal semi-transparan.
- **Scrollback (`st-scrollback-0.9.2.diff`)** — gulir riwayat terminal dengan `Shift + PageUp` / `Shift + PageDown`.
- **Scrollback Mouse (`st-scrollback-mouse-0.9.2.diff`)** — gulir riwayat terminal langsung memakai *scroll wheel* mouse.
- **Zoom Cepat** — `Ctrl + +` / `Ctrl + =` untuk perbesar, `Ctrl + -` untuk perkecil, `Ctrl + Shift + Home` untuk reset.

</details>

---

## ◈ keybinds

> `Mod` = tombol **Super** (Windows)

<details open>
<summary><b>aplikasi & utilitas</b></summary>

| Keybind | Aksi | Perintah |
| :--- | :--- | :--- |
| `Mod + t` | Buka terminal | `st` |
| `Mod + p` | App launcher | `rofi -show drun` |
| `Mod + Shift + w` | Pindah jendela | `rofi -show window` |
| `Mod + Shift + e` | Power menu | `~/.config/rofi/powermenu.sh` |
| `Mod + e` | File manager | `pcmanfm` |
| `Mod + v` | Riwayat clipboard | `clipmenu` |
| `Mod + Shift + s` | Screenshot area ke clipboard | `scrot -s` + `xclip` |

</details>

<details>
<summary><b>jendela & layout</b></summary>

| Keybind | Aksi |
| :--- | :--- |
| `Mod + j / k` | Fokus jendela berikutnya / sebelumnya |
| `Mod + h / l` | Perkecil / perbesar area master (`±0.05`) |
| `Mod + i / d` | Tambah / kurangi jumlah master |
| `Mod + Enter` | Tukar jendela aktif dengan master |
| `Mod + Tab` | Kembali ke tag sebelumnya |
| `Mod + Shift + c` | Tutup jendela aktif |
| `Mod + Shift + t` | Layout **Tile** (``) |
| `Mod + f` | Layout **Floating** (``) |
| `Mod + m` | Layout **Monocle** (``) |
| `Mod + Space` | Siklus layout |
| `Mod + Shift + Space` | Toggle floating pada jendela aktif |
| `Mod + b` | Tampilkan / sembunyikan bar |

</details>

<details>
<summary><b>tag & monitor</b></summary>

| Keybind | Aksi |
| :--- | :--- |
| `Mod + 1..9` | Pindah ke tag 1–9 |
| `Mod + Shift + 1..9` | Pindahkan jendela ke tag 1–9 |
| `Mod + Ctrl + 1..9` | Tampilkan gabungan beberapa tag |
| `Mod + 0` | Lihat semua tag |
| `Mod + Shift + 0` | Tempelkan jendela ke semua tag |
| `Mod + , / .` | Pindah fokus monitor |
| `Mod + Shift + , / .` | Pindahkan jendela ke monitor lain |
| `Mod + Shift + q` | Keluar dari `dwm` |

</details>

<details>
<summary><b>tombol fungsi & media</b></summary>

| Keybind | Aksi |
| :--- | :--- |
| `F1` / `XF86AudioMute` | Mute / unmute audio (`wpctl`) |
| `F2` / `XF86AudioLowerVolume` | Turunkan volume 5% |
| `F3` / `XF86AudioRaiseVolume` | Naikkan volume 5% (maks 100%) |
| `F4` / `XF86MonBrightnessDown` | Redupkan layar 5% (`brightnessctl`) |
| `F5` / `XF86MonBrightnessUp` | Terangkan layar 5% |
| `F8` | Mirror layar ke `HDMI-A-0` (`xrandr`) |
| `F11` | Screenshot area ke clipboard (`scrot -s` + `xclip`) |

</details>

---

## ◈ cara memakai & instalasi

### 1. pasang dependensi (Arch Linux)

```sh
sudo pacman -S --needed base-devel libx11 libxft libxinerama libxrender pkgconf \
    rofi clipmenu feh picom pcmanfm scrot xclip \
    brightnessctl wireplumber xorg-xinit xorg-xrandr xorg-xsetroot \
    ttf-jetbrains-mono-nerd noto-fonts-emoji
```

### 2. compile & install `dwm` dan `st`

```sh
git clone https://github.com/Diavalga/minimal-dusk-dwm.git ~/.suckless
cd ~/.suckless

cd dwm && sudo make clean install
cd ../st && sudo make clean install
```

> **Tip kustomisasi:** setiap kali mengubah `dwm/config.h` atau `st/config.h`, jalankan ulang `sudo make clean install` di direktori masing-masing, lalu keluar dari sesi dengan `Mod + Shift + q` dan masuk kembali.

### 3. settingan `~/.xinitrc`

Simpan konfigurasi berikut ke `~/.xinitrc` untuk memuat wallpaper, `picom`, status bar, clipboard daemon, dan `powerwatch.sh` sebelum menjalankan `dwm`:

```sh
<<<<<<< HEAD
#!/bin/sh
pkill -f dwmstatus.sh
~/.fehbg
picom -b &
~/.local/bin/dwmstatus.sh &
export CM_LAUNCHER=rofi
clipmenud &
pkill -f powerwatch.sh
~/.local/bin/powerwatch.sh &
=======
sudo pacman -S base-devel libx11 libxft libxinerama \
    rofi feh xcompmgr pcmanfm scrot xclip \
    brightnessctl wireplumber \
    ttf-jetbrains-mono-nerd noto-fonts-emoji
```

</details>

<details>
<summary><b>~/.xinitrc</b></summary>

```sh
#!/bin/sh
pkill -f dwmstatus.sh
~/.fehbg
xcompmgr &
~/.local/bin/dwmstatus.sh &
>>>>>>> ebb4053c3934d791273a5a01bf6774a16ff2baf8
exec dwm
```

<details>
<summary><b>contoh skrip <code>~/.local/bin/dwmstatus.sh</code></b> (opsional, untuk CPU · RAM · Baterai · Jam)</summary>

Simpan di `~/.local/bin/dwmstatus.sh` lalu jalankan `chmod +x ~/.local/bin/dwmstatus.sh`:

```sh
#!/bin/sh
prev_total=0
prev_idle=0

while true; do
    read -r _ u n s i io irq sirq st _ < /proc/stat
    idle=$((i + io))
    total=$((u + n + s + i + io + irq + sirq + st))
    dt=$((total - prev_total))
    di=$((idle - prev_idle))
    if [ "$dt" -gt 0 ]; then cpu=$((100 * (dt - di) / dt)); else cpu=0; fi
    prev_total=$total
    prev_idle=$idle

    ram=$(free -h | awk '/Mem:/{print $3}')

    bat=$(ls -d /sys/class/power_supply/BAT* 2>/dev/null | head -n1)
    if [ -n "$bat" ]; then
        cap=$(cat "$bat/capacity")
        stat=$(cat "$bat/status")
        case "$stat" in
            Charging) mark="+" ;;
            *)        mark=""  ;;
        esac
        batt="BAT ${cap}%${mark}"
    else
        batt="AC"
    fi

    xsetroot -name " CPU ${cpu}%  |  RAM ${ram}  |  ${batt}  |  $(date '+%a %d %b %H:%M') "
    sleep 2
done
```

</details>

### 4. jalankan desktop

Setelah login di TTY, jalankan:

```sh
startx
```

---

<div align="center">

## ◈ lisensi

`dwm` dan `st` berlisensi MIT/X Consortium — lihat file `LICENSE` di masing-masing direktori.

<br>

<sub>✦ made with deep purple · <b>DIAVALGA</b> ✦</sub>

</div>
