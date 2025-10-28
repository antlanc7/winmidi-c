# 🎹 winmidi-c

A minimal **C program using the Windows Multimedia (WinMM) API** to list MIDI input devices and display real-time MIDI event data from them.

This project is designed as a small educational example of how to use `mmsystem.h` (`winmm.lib`) to receive MIDI input on Windows.

---

## 🪟 Features

- Enumerates all available MIDI input devices  
- Prints incoming MIDI messages in hexadecimal format  
- Uses a **callback-based** event handler

---

## 🧩 Requirements

- Windows 10 or later  
- [CMake](https://cmake.org/) (≥ 3.15)
- A C compiler:
  - **MSVC** (Visual Studio or Build Tools)
  - **MinGW-w64** (GCC for Windows)

---

## ⚙️ Building

### 🧰 With MSVC (Visual Studio 2022)

```bash
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build
cmake --build build --config Release
```

Your executable will be at:

```
build/Release/winmidi-c.exe
```

---

### 🧰 With MinGW (GCC)

```bash
cmake -G "MinGW Makefiles" -S . -B build
cmake --build build
```

Your executable will be at:

```
build/winmidi-c.exe
```

---

## ▶️ Running

Simply run:

```bash
build/winmidi-c.exe
```

Example output:

```
Found 2 devices
Device 0: MIDI Keyboard
Device 1: Virtual MIDI Port
MIDI input opened
event: MIDI input ID 0 data: 90 3C 7F
event: MIDI input ID 0 data: 80 3C 00
```

To exit, press Q or ESC key.

---

## 🧠 How It Works

- `midiInGetNumDevs()` — counts available MIDI input devices  
- `midiInGetDevCaps()` — retrieves device names  
- `midiInOpen()` — opens a MIDI input device and sets up a callback (`MidiInProc`)  
- `midiInStart()` — starts receiving data  
- The callback receives messages like:
  - **MM_MIM_OPEN**
  - **MM_MIM_DATA**
  - **MM_MIM_CLOSE**

MIDI event bytes are printed in hexadecimal.

---

## 📚 References

- [Microsoft Docs — mmeapi.h](https://learn.microsoft.com/it-it/windows/win32/api/mmeapi/)

---

## 🧾 License

[MIT License](LICENSE)
