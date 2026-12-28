<p align="center">
 <img width="256" height="276" alt="ICON" src="IMG/ICON.png"/>
 <img width="1600" height="901" alt="CONTENT1" src="IMG/CONTENT1.jpg"/>
 <img width="1919" height="1079" alt="CONTENT2" src="IMG/CONTENT2.png"/>
</p>

**INWAY** is a tiny peer-to-peer remote desktop for Windows PCs on the same local network: one EXE, no account, no cloud, nothing to install.

I made INWAY for the people around me who never used a PC in their lives. When they need help, they should not have to read a 9 digit ID over the phone or click through ten windows. They open INWAY, read two short things from a box (`2.147` and `942 853`), and that's it. The tools everyone knows send everything through the internet. Inside one building there is no reason to: a LAN is faster, and nothing leaves it.

* **One EXE, both sides.** The same `INWAY.exe` shares this PC and controls other PCs. Copy it and run it.
* **Windows 7 to 11, 64-bit and 32-bit.** `INWAY.exe` for 64-bit Windows, `INWAY32.exe` for 32-bit Windows. They connect to each other.
* **Made for people who never used a PC.** The address is only the last two numbers (`2.253`), the code is split in two (`942 853`), every screen is a coloured box, and it speaks English and Turkish.
* **Local network only.** No account, no server, no internet needed. The firewall rule I add only lets in PCs from the same network.
* **Works where others stop.** Installed as a service, it works on the lock screen, the login screen, in Task Manager and in "Do you want to allow this app?" popups, and it can send **`CTRL` + `ALT` + `DEL`**.
* **Copy here, paste there.** Text, files and folders, both ways, with plain `CTRL` + `C` and `CTRL` + `V`. Files only go over when you paste them, with the normal Windows copy window.
* **Smooth when it matters.** Moving parts of the screen are sent as JPEG, then sent again sharp a moment after they stop.
* **Admin rights only where they are needed.** INWAY opens without them. The PC being controlled asks for them when a session starts; the PC that connects never needs them.
* **Updates itself.** It checks the GitHub releases on start and checks every download with the SHA-256 GitHub gives.

> **Use INWAY only on PCs you own, or where the owner and the person at that PC agreed.** See **[DISCLAIMER.md](DISCLAIMER.md)**.

<details>
  <summary><strong>Table of Contents</strong></summary>

- [Download](#download)
  - [Which EXE?](#which-exe)
- [How to use](#how-to-use)
  - [Share this PC](#share-this-pc)
  - [Connect to another PC](#connect-to-another-pc)
  - [Inside the remote window](#inside-the-remote-window)
  - [Command line](#command-line)
  - [Shortcut .bat files](#shortcut-bat-files)
  - [Through another PC](#through-another-pc)
  - [Servers: always on](#servers-always-on)
  - [Moving PCs from CONNECT to INWAY](#moving-pcs-from-connect-to-inway)
- [Updates](#updates)
  - [Making a release](#making-a-release)
- [How to compile](#how-to-compile)
  - [32-bit](#32-bit)
  - [Files](#files)
- [Languages](#languages)
- [How it works](#how-it-works)
- [Security](#security)
  - [Event log](#event-log)
- [Legal](#legal)
- [Extras](#extras)

</details>

---

# Download

> **The newest INWAY.exe is always here:**
> 
> **[Latest release][__RELEASES__]**

Put the same `INWAY.exe` on both PCs and open it. It needs no admin rights to open. The first time, Windows asks if INWAY may use the network: click **Allow access**.

## Which EXE?

| Windows                     | EXE           |
| --------------------------- | ------------- |
| 64-bit Windows 7, 8, 10, 11 | `INWAY.exe`   |
| 32-bit Windows 7, 8, 10     | `INWAY32.exe` |

Not sure? Look at **System type** in **Settings > System > About** (Windows 7: **Control Panel > System**). The two EXEs work together: a 32-bit PC can control a 64-bit PC and the other way around. Each one updates itself to its own kind, and both install the server into the same `C:\Program Files\INWAY`, so `-install` with one replaces the other.

**On Windows 7** INWAY works the same, with two small differences:

* The black window has its colours, but the boxes are drawn with `+`, `-` and `|`, because the old console can't show box lines.
* The update check needs TLS 1.2, which Windows 7 only has after update **KB3140245**. Without it, INWAY works normally but can't update itself: download the new EXE by hand.

---

# How to use

## Share this PC

Open `INWAY.exe`. Sharing starts by itself. The yellow box shows two things:

```
  ┌─ LET SOMEONE CONTROL THIS PC ──────────────┐
  │                                            │
  │  Address   2.147                           │
  │  Name      OFIS-PC                         │
  │  Code      942 853                         │
  │                                            │
  │  Give them the code, or just click Accept  │
  │  when the window pops up.                  │
  └────────────────────────────────────────────┘
```

Tell them the **Address** or the **Name**. Then either tell them the **Code** too, or don't, and click **Accept** when the INWAY window pops up on your screen. While someone is connected, a small window in the corner says who it is (`100.80.120.66 - LAPTOP-D746JUV9`) and has a **Disconnect** button, and a yellow arrow with their PC's name shows where their mouse is. When you take your mouse back, the arrow stays where they left theirs.

When someone connects, Windows asks if INWAY may use **admin rights for that session**:

| Answer                    | What they can do                                                   |
| ------------------------- | ------------------------------------------------------------------ |
| **Yes**                   | Everything, also admin windows like Task Manager                   |
| **No**                    | Everything else. Windows doesn't let them click into admin windows |
| Nobody answers in 30 sec. | Same as **No**                                                     |

With **Yes**, a hidden admin copy of INWAY serves the session and the normal one passes the data to it inside this PC. The PC that connects never asks for admin rights.

## Connect to another PC

Open `INWAY.exe` and type the **Address** or the **Name** shown on the other PC, then press Enter.

* `2.253` means `192.168.2.253`: the first two numbers come from your own PC. A full address works too.
* **The name doesn't change** when the router gives that PC a new address, so for PCs you connect to often, use the name: `OFIS-PC`. INWAY asks your network for it itself and **the INWAY on that PC answers**, so the name works even when Windows can't find that PC (a "Public" network, network discovery off). Windows looks it up at the same time too (the router, the PCs around, a VPN like Tailscale). When no PC answers to that name, INWAY says so: then use the address.
* Then type the **Code**, or just press Enter: the other PC gets an **Accept / Cancel** window.

The other screen opens in a new window. Close that window to stop.

## Inside the remote window

| What                   | How                                                                     |
| ---------------------- | ----------------------------------------------------------------------- |
| Mouse, keyboard        | Just use them, they go to the other PC                                  |
| Windows key            | Works too, also `WIN` + `R`, `WIN` + `E` and so on                      |
| `CTRL` + `ALT` + `DEL` | The menu at the top, or press **`CTRL` + `ALT` + `END`**                |
| Copy and paste         | `CTRL` + `C` on one PC, `CTRL` + `V` on the other. Text, files, folders |
| Stop                   | Close the window, or press `CTRL` + `C` in the black window             |

Copied text goes over the moment you copy it, and **`CTRL` + `V` on the other PC always waits for it**, also when one INWAY runs inside another. Something copied **before** you connected stays on its PC: copy it again.

**Copied files and folders go over when you paste them, not when you copy them.** `CTRL` + `C` only sends the list. `CTRL` + `V` on the other PC starts the download, with the normal Windows copy window: progress bar, time left, **Cancel**. There is no size limit, and it works in both directions.

> **Paste them into a folder or the desktop.** A program that only takes real files (an upload box in a browser, for example) sees nothing on the clipboard: paste into a folder first, then take them from there.

When the other PC has an INWAY older than **20.26.12.09**, files still go the old way: right away, into a temp folder on the other PC, up to 4 GB per copy.

## Command line

| Command                        | What it does                                                          |
| ------------------------------ | --------------------------------------------------------------------- |
| `INWAY.exe`                    | Share this PC and ask for another one to control                      |
| `INWAY.exe -p 938572`          | Use this code instead of a random one                                 |
| `INWAY.exe -c 2.253 948248`    | Connect to `2.253` with that code. INWAY closes when the session ends |
| `INWAY.exe -c 2.253`           | Same, but they click Accept                                           |
| `INWAY.exe -c OFIS-PC 948248`  | Same, with the PC's name instead of its address                       |
| `INWAY.exe -c A 482382 2.253`  | Reach `2.253` through PC `A` (see "Through another PC")               |
| `INWAY.exe -install -p 938572` | Share this PC all the time, also on the lock screen (servers)         |
| `INWAY.exe -install`           | Same, with a random code (or the one the server already has)          |
| `INWAY.exe -allow 10.0.0.5`    | Only `10.0.0.5` can connect (a list works too, see "Servers")         |
| `INWAY.exe -uninstall`         | Remove that again                                                     |
| `INWAY.exe -removeold`         | Remove the old CONNECT tool from this PC                              |
| `INWAY.exe -lang tr`           | Language: `en` or `tr` (normally it follows Windows)                  |
| `INWAY.exe -noupdate`          | Don't look for a new version this time                                |
| `INWAY.exe -h`                 | Show these                                                            |

A code can be written with a space too: `-p 938 572`.

## Shortcut .bat files

`-c` connects once and closes INWAY when you close the remote window or when the other PC hangs up. Once connected, the black window hides itself, so only the other screen is left. So a shortcut is one line:

```bat
@echo off
cd /d "%~dp0"
INWAY.exe -c OFIS-PC 938572
```

With the PC's **name** the shortcut keeps working when the router gives that PC a new address.

Don't put `pause` at the end, or the black window stays open. When the `.bat` goes on after INWAY, the black window comes back by itself when the session ends.

## Through another PC

A PC you can reach (over Tailscale, for example) can **pass you on to the PCs next to it**, which you can't reach yourself. First the PC you can reach, then the one behind it, each with its code:

```bat
INWAY.exe -c 100.80.120.66 482382 2.253 948248
```

**Each code can be left out.** Then someone at that PC clicks **Accept**, like always:

```bat
INWAY.exe -c 100.80.120.66 2.253
INWAY.exe -c 100.80.120.66 482382 2.253
INWAY.exe -c 100.80.120.66 2.253 948248
```

* **The PC in between only passes the connection on.** It doesn't draw the screen a second time like INWAY inside INWAY does, so it is as fast as that link allows. It can still be controlled itself at the same time.
* **The PC behind it is looked up there, on that network:** `2.253` is `192.168.2.253` of that network, and its name works too (`DESKTOP-31QN5QS`).
* **The PC behind it** asks for its own code or Accept as usual. It sees the PC in between as the one controlling it.
* Only local network addresses are passed on (`10.x`, `172.16-31.x`, `192.168.x`), so the PC in between is no door to the internet.
* Up to 4 PCs in between: `-c A B C D`.
* **The PC in between needs INWAY 20.26.11.24 or newer.** An older one takes the request for a wrong code.

## Servers: always on

On a PC that stays on all the time, run this **once**:

```bat
INWAY.exe -install -p 938572
```

Without `-p`, it picks a random code and shows it in the green box when it is done, together with the address and the PC's name. When the PC already has a server, `-install` without `-p` keeps that server's code, so running it again never changes the code by surprise.

Windows asks for admin rights, and **the answer decides what kind of server it becomes**:

| Answer  | Server                                                                                         |
| ------- | ---------------------------------------------------------------------------------------------- |
| **Yes** | **The full server.** A Windows service, works on the lock screen too (see the list below)      |
| **No**  | **The normal-rights server.** Starts with no window when you sign in, works until you sign out |

With **Yes**, INWAY copies itself to `C:\Program Files\INWAY`, installs a Windows service called **INWAY**, and opens the firewall for the local network only. The admin part runs hidden and the result shows in the normal window, so a remote session never gets stuck behind an admin window. From now on that PC is shared all the time:

* on the lock screen and the login screen, also right after a restart,
* in Task Manager and other admin windows,
* in "Do you want to allow this app?" popups,
* and **`CTRL` + `ALT` + `DEL`** works from the menu.

The person at that PC still sees the small "2.253 is controlling this PC" window with its **Disconnect** button. The service runs with system rights, so it doesn't show that window itself: it starts a small helper as the person signed in, with that person's normal rights. A window with system rights on someone's desktop would be a way into the whole PC. **Copy and paste work the same way:** a helper running as the person signed in does them, never the service.

With **No**, INWAY copies itself to `%LOCALAPPDATA%\INWAY` and starts from your account's sign-in list, with no window. It can't use admin windows or the lock screen, and the first time Windows asks about the firewall like for any program. To make it the full server later, run the same `-install` again and click **Yes**: the full server replaces it.

**A server takes the code, or asks for Accept.** Without the code, the person signed in at the server gets the same **Accept / Cancel** window as on a normal INWAY (the full server shows it with that person's normal rights, like the small window above). When the server is **locked, or nobody is signed in**, there is nobody to click, so then **only its code works**. Too many wrong codes ban that address for a while (see [Security](#security)).

To change the code, run `-install` again with the new one after `-p`. To take it out: `INWAY.exe -uninstall`. It only asks for admin rights when the full server is installed.

**Only some PCs may connect: `-allow`.** Give the addresses of the PCs you control servers from, or whole networks (`/24`), separated by commas, without spaces, up to 32:

```bat
INWAY.exe -install -p 938572 -allow 192.168.1.10,192.168.1.11,10.8.0.0/24
```

The server then **turns every other address away right away**: it doesn't look at its code or ask for **Accept**, it only says "not on my list" and which address it saw the connection come from. So the PC that was turned away shows **which PC refused it and the address to add**, even through another PC, where a router or VPN on the way may show you under a different address. The firewall rule takes the same list instead of "local network". Running `-install` again without `-allow` lets the whole local network in again.

When the first PC is typed as a name (`-c KEVSERSERVER`) and it turns that address away, INWAY tries the name's other address once, a Tailscale one first. A server that only takes its Tailscale address still works by name.

**Servers update themselves.** The service asks GitHub for a new release every 6 hours. The first check comes 3 to 15 minutes after it starts, and the times are spread a little, so many servers behind one internet connection don't all ask at once. A new `INWAY.exe` is downloaded and checked against GitHub's SHA-256, then it **waits until nobody is connected**: it never drops a session. Then it stops the service, takes the place of the old EXE and starts the service again. The code, the `-allow` list, the port and the firewall rule stay the same. What happens is written to `C:\Program Files\INWAY\INWAY.log`.

**A server also looks just before it lets someone in** (at most once in 10 minutes, GitHub allows 60 looks an hour). When a new INWAY is out, it answers "updating", updates itself, and the other PC connects again by itself a few seconds later. The normal-rights server does all of this too.

To keep a server on manual updates, install it like this:

```bat
INWAY.exe -install -p 938572 -noupdate
```

> **Installing from far away:** over a normal INWAY session, the Windows **Yes** prompt can't be clicked remotely: someone at that PC has to click it (or click **No** for the normal-rights server). Over the background service (or the old CONNECT service) you can click it yourself. That's why moving PCs over works through CONNECT.

> **Why a service?** Windows only lets programs with system rights see the lock screen and admin windows, and only a service may press `CTRL` + `ALT` + `DEL`. A normal INWAY gets admin rights for one session when someone clicks **Yes**, which covers Task Manager and other admin windows, but not the lock screen.

## Moving PCs from CONNECT to INWAY

INWAY uses its own port (`50506`), service name and folder, so it can run next to the old CONNECT tool. That's how I move a PC over from far away without losing it:

1. Connect to the PC with the old **CONNECT**.
2. On that PC, download `INWAY.exe` from the [latest release][__RELEASES__] and run `INWAY.exe -install -p 938572`.
3. Close CONNECT and connect again, now with **INWAY**.
4. Through INWAY, run `INWAY.exe -removeold` on that PC. It removes the old service, its firewall rule and `C:\Program Files\CONNECT`.
5. Done. Next PC.

---

# Updates

Every time INWAY starts, it asks GitHub for the latest release and reads the **SHA-256** GitHub gives for its `INWAY.exe` (the `digest` you see under every release file; the 32-bit one reads `INWAY32.exe`). Then it hashes **its own EXE**. **Different hash = update.** So two releases on the same day (`20.26.11.17-Mk1145`, then `20.26.11.17-Mk1151`) work too.

Two rules keep it safe:

* **Never backwards.** A release whose date is older than the running EXE's version is never installed.
* **Never in the source folder.** An `INWAY.exe` that sits next to `src\inway.h` is a test build, so it never replaces itself. Copy it somewhere else to test the updater.

When an update is due:

1. It downloads `INWAY.exe` (or `INWAY32.exe`) of that release into `%TMP%` and checks its SHA-256 against the same `digest` again. Wrong or missing: no update.
2. It starts the new EXE and leaves it a small note in `%TMP%` that says where the old EXE is. The old one closes.
3. The new one reads the note, puts itself in the old one's place, deletes the note and goes on with the same command line.

No network or a GitHub rate limit: INWAY just starts as it is. `-noupdate` skips the check.

The copy in `C:\Program Files\INWAY` belongs to the background service, and the service updates it by itself. The normal-rights server in `%LOCALAPPDATA%\INWAY` updates itself the same way, every 6 hours (see [Servers: always on](#servers-always-on)).

## Making a release

1. Set the new version in [`src/version.h`](src/version.h) and in the version details of [`res/inway.rc`](res/inway.rc) (`FILEVERSION`, `PRODUCTVERSION`, `Build`, `BuildDate`, `FileVersion`, `ProductVersion`, in both languages). It is the date: `YY.YY.MM.DD`, so 2026/11/17 is `20.26.11.17`.
2. Build with `MAKE.bat` and `MAKE32.bat`.
3. Make a GitHub release. The tag **starts with the date**, anything after it is yours: **`20.26.11.17-Mk1151`**. Attach **`INWAY.exe`** and **`INWAY32.exe`** with exactly those names. A release without `INWAY32.exe` is fine too: the 32-bit copies just stay as they are.

That's all. GitHub makes the SHA-256 by itself, so there is no `.sha256` file to upload.

> **Packing and signing:** do it in this order: **UPX first, then sign, then upload.** UPX breaks a signature, so signing comes last. GitHub's SHA-256 is made from the file you upload, so the updater checks exactly the packed and signed EXE.

---

# How to compile

You need **Windows 10 or 11** and **MinGW-w64** (`gcc` and `windres`). I use the one from [WinLibs][__WINLIBS__]; [MSYS2][__MSYS2__] works too. Put its `bin` folder in `PATH`, then:

```bat
MAKE.bat
```

`INWAY.exe` appears next to `MAKE.bat`. `MAKE.bat clean` removes the build files.

Without `MAKE.bat` it is two lines:

```sh
windres --codepage=65001 -I src -I res -i res\inway.rc -O coff -o inway.res.o
gcc -std=c99 -O2 -Isrc src\*.c inway.res.o -o INWAY.exe -static -s -lws2_32 -lgdi32 -luser32 -ladvapi32 -lshell32 -lole32 -loleaut32 -luuid -lurlmon -lwinhttp -lbcrypt -lwindowscodecs
```

`MAKE.bat` stops when its `gcc` makes 32-bit programs, so a 32-bit `INWAY.exe` can never end up in a release by mistake.

## 32-bit

`MAKE32.bat` builds `INWAY32.exe`. It needs a **32-bit MinGW-w64**. The easy way: download the **Win32 (i686)** MSVCRT zip from [WinLibs][__WINLIBS__] and unpack it to `C:\`, so `C:\mingw32\bin\gcc.exe` exists. Nothing to add to `PATH`. MSYS2's MINGW32 (`pacman -S mingw-w64-i686-gcc`) works too. `MAKE32.bat` looks for `i686-w64-mingw32-gcc` or a 32-bit `gcc` in `PATH`, then `C:\mingw32\bin`, then `C:\msys64\mingw32\bin`, so the 64-bit one can stay in `PATH`.

> **Visual Studio can't do it.** The compiler of Visual Studio 2026 no longer makes programs for Windows 7, and Visual C++ 6 is far too old for the Windows parts INWAY uses (WinHTTP, BCrypt, WIC).

```bat
MAKE32.bat
```

`INWAY32.exe` appears next to it, the build files go to `build32`. `MAKE32.bat clean` removes them.

> **For Windows 7, take an MSVCRT build, not UCRT.** A UCRT build only starts on Windows 7 after an extra Windows update.

## Files

| File                                 | What it is                                                               |
| ------------------------------------ | ------------------------------------------------------------------------ |
| [`src/main.c`](src/main.c)           | Command line, main screen, `-c`, `-install`                              |
| [`src/inway.h`](src/inway.h)         | First include of every file: Windows version, port, protocol             |
| [`src/version.h`](src/version.h)     | The version, used by the code                                            |
| [`src/host.c`](src/host.c)           | Sharing side: screen, mouse, keyboard, code check                        |
| [`src/viewer.c`](src/viewer.c)       | Controlling side: the remote window, Windows key, `CTRL` + `ALT` + `DEL` |
| [`src/codec.c`](src/codec.c)         | Lossless tile packer and JPEG through Windows Imaging Component          |
| [`src/clipboard.c`](src/clipboard.c) | Copy and paste of text, files and folders                                |
| [`src/cliphelp.c`](src/cliphelp.c)   | The service's copy and paste helper, runs as the person signed in        |
| [`src/eventlog.c`](src/eventlog.c)   | Who came and what happened, into Windows' Event log                      |
| [`src/vfiles.c`](src/vfiles.c)       | Files that only download when they are pasted (virtual files)            |
| [`src/cursor.c`](src/cursor.c)       | The yellow arrow with the other PC's name                                |
| [`src/htmlui.c`](src/htmlui.c)       | The styled popups (MSHTML, like HTA files)                               |
| [`src/service.c`](src/service.c)     | Service, lock screen, `-install`, `-uninstall`, `-removeold`             |
| [`src/update.c`](src/update.c)       | GitHub release auto updater                                              |
| [`src/net.c`](src/net.c)             | Sockets, short addresses, codes                                          |
| [`src/console.c`](src/console.c)     | Colours and boxes in the black window                                    |
| [`src/lang.c`](src/lang.c)           | Every sentence, in English and Turkish                                   |
| [`src/text.c`](src/text.c)           | Growing text buffer, UTF-8 helpers                                       |
| [`res/inway.rc`](res/inway.rc)       | Icon, manifest, popups, version details (plain text)                     |
| [`res/accept.htm`](res/accept.htm)   | "2.253 wants to control this PC"                                         |
| [`res/banner.htm`](res/banner.htm)   | "2.253 is controlling this PC"                                           |
| [`MAKE.bat`](MAKE.bat)               | Builds `INWAY.exe`                                                       |
| [`MAKE32.bat`](MAKE32.bat)           | Builds `INWAY32.exe`                                                     |

---

# Languages

INWAY picks Turkish when Windows is in Turkish, English otherwise. `-lang en` or `-lang tr` overrides it.

Every sentence is in [`src/lang.c`](src/lang.c), one table per language. To add one, copy the English table, translate it, and pick it in `LANG_INIT()`. The boxes wrap long lines by themselves, so a longer translation never breaks them. A missing sentence falls back to English.

---

# How it works

* **The screen** is cut into 64 x 64 tiles. Only tiles that changed are sent, packed with a tiny lossless coder in the spirit of QOI.
* **When a lot changes at once** (a window opens, a video plays), the changed rows go as a few JPEG pictures instead, many times smaller. A moment after they stop changing, the same tiles are sent again lossless, so text is always sharp in the end. Up to 60 frames a second while things move.
* **The viewer** redraws only the part that changed, the fast way while moving and the smooth way once still.
* **Mouse, keys and clipboard** go the other way on the same connection. Everything is a small message: a type, a size, the data.
* **Copied files** go as a list first: every file and folder with its size and its path inside the copy. The other PC puts them on its clipboard as **virtual files**, the same way a ZIP folder does. When Explorer pastes them, it reads them through INWAY, and INWAY asks for 4 MB at a time, always 8 MB ahead. Paths that try to leave the folder they are pasted in (`..`, `C:`, `\`) are refused.
* **The PC name** of the viewer comes right behind its code, so the other side can show `100.80.120.66 - LAPTOP-D746JUV9` instead of only the address.
* **Through another PC**, the viewer sends "pass me on to `2.253`" instead of a code. After its own code or Accept, that PC connects to `2.253` and from then on only copies the bytes both ways.

---

# Security

> **INWAY is for a network you trust.**

* **The connection is not encrypted.** Someone who can watch the traffic on your network can see the screen and the keys, also a password typed on the lock screen. Use it at home or in your office, not on a public network.
* **Who gets in:** only someone with the code, or someone you click **Accept** for. Every wrong code costs 2 seconds, and one address tries one code at a time.
* **The open port alone gives nothing.** INWAY has no "run this program" or "run this script" message: without the code or an **Accept**, the other PC gets no screen, no keys and no files. **With the code, it gets the screen, the mouse and the keyboard**, so it can do whatever the person signed in can do. On the lock screen it still needs that PC's Windows password. **Treat a server's code like a password:** a different one on every server.
* **Too many wrong codes ban that address.** Every 5th wrong code in a row: **10 seconds**, then **30 seconds**, **5 minutes**, **10 minutes**, **20 minutes**, and after that twice as long every time (40 minutes, 80 minutes ...), at most a day. They see how long they still have to wait. While banned, that address can't even ask for **Accept**. The right code, or a day without a wrong one, forgets it.
* **Going through a PC** needs that PC's code or Accept first, and only reaches PCs on its local network. The PC behind it still asks for its own code or Accept.
* **The firewall rule** made by `-install` only accepts PCs from the local network. The service also opens UDP `50506` for the local network only, so other INWAYs can find the PC by its name. It answers nothing but its own name.
* **`-allow` closes the rest.** With a list, the server turns other addresses away before reading anything they send: they only learn that they're not on the list and which address the server saw. Both firewall rules take the same list. A PC that is not on the list can't guess codes, can't ask for **Accept** and can't go through that server.
* **A server's code** is kept in `HKLM\SOFTWARE\INWAY`, which **only SYSTEM and admins can read**, not on the service's command line: other programs and accounts on that PC (a web server's or a database's account, for example) can't read it. A server installed by an older INWAY moves its code there the first time it starts with this version. The normal-rights server keeps it in the sign-in list of that account.
* **Copy and paste never run with system rights.** The service passes them to a helper that runs as the person signed in, with a one-time secret over `127.0.0.1`. Files, folders and the clipboard are only touched with that person's rights, in that person's own temp folder, and links (junctions) in there are removed, never followed.
* **What a server does is written down.** Who connected, wrong codes, bans, refused addresses and updates go into `INWAY.log` next to its EXE (`C:\Program Files\INWAY` for the service). Past 1 MB it becomes `INWAY.old.log` and a new one starts.
* **And into Windows' Event log**, the Application log, source **INWAY** (see [Event log](#event-log) below).
* **At most 64 connections are answered at once.** More are closed right away, so a flood of connections can't take the PC down.
* **The remote window only unpacks JPEG** from the other PC, through Windows' own JPEG decoder, never another picture format.
* **Admin rights stay inside the controlled PC.** The hidden admin copy only talks to INWAY on the same PC (`127.0.0.1`), and only after it sends a one-time secret.

## Event log

Every INWAY that shares its screen also writes who controlled the PC, **from which computer and for how long**, wrong codes, bans, "not let in" and refused addresses into Windows' **Application** log, source **INWAY**. Event Viewer shows them in English or Turkish, and **[USRMNGR](https://github.com/Maximum-Tension/USRMNGR)** shows them on its Logs page. Refused addresses are written at most once a second, so a port scan can't push older events out of the log.

| Event ID | What happened                                     | Level       |
| -------- | ------------------------------------------------- | ----------- |
| 1000     | Connected with the code, controlling the PC       | Information |
| 1001     | Let in with **Accept**, controlling the PC        | Information |
| 1002     | Stopped controlling (how many seconds)            | Information |
| 1003     | Wrong code                                        | Warning     |
| 1004     | Banned after wrong codes (for how many seconds)   | Warning     |
| 1005     | Not let in (someone at the PC said no)            | Warning     |
| 1006     | Not on the `-allow` list, turned away             | Warning     |
| 1007     | Went through this PC to another one (its address) | Information |

Each event has three texts, in this order: the other PC's address, its name (`-` when it didn't send one) and the detail in brackets above (`-` when there is none). The words Event Viewer shows come from `INWAY-events.dll` next to the service's EXE: a copy of `INWAY.exe`, so Windows keeping it open never stops an update.

---

# Legal

> **Use INWAY only on PCs you own, or where the owner and the person at that PC agreed.**

Whoever runs INWAY decides which PC it connects to, and is responsible for that. INWAY comes without any warranty (GPL-3.0, sections 15 and 16), and changed copies are not mine. The whole text, also in Turkish, is in **[DISCLAIMER.md](DISCLAIMER.md)**.

---

# Extras

* Found a bug or have an idea? [Open an issue][__ISSUES__].
* INWAY is open source under the **[GPL-3.0](LICENSE)** license.

© 2026 Teoman Deniz - [maximum-tension.com][__SITE__]

[__RELEASES__]: https://github.com/Maximum-Tension/INWAY/releases/latest
[__ISSUES__]: https://github.com/Maximum-Tension/INWAY/issues
[__WINLIBS__]: https://winlibs.com/
[__MSYS2__]: https://www.msys2.org/
[__SITE__]: https://maximum-tension.com
