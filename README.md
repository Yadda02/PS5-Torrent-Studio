# PS5 Torrent Studio

PS5 Torrent Studio is a homebrew torrent-management web application for compatible PS5 homebrew environments. Manage your own authorized downloads from a web browser on your console or another device on your local network.

## v0.4 — Media launcher update

The v0.4 backend now has a companion PS5 application shortcut. The developer has reported that the updated launcher installs and works on their PS5. Compatibility on other firmware versions and setups has not yet been confirmed.

### What's new

- Added a clickable PS5 Torrent Studio tile for the Media tab, with a dedicated application icon.
- Added a browser deep link to `http://127.0.0.1:6800/` so the console can open its local Torrent Studio interface.
- Fixed the launcher installation failure (`0x80B21185`) on the tested setup by rebuilding the package with one PlayGo chunk and the free application DRM classification, rather than the initial 64-chunk/upgradable configuration.
- Kept the existing v0.4 ELF backend separate from the launcher, so the working download engine does not need to be replaced to add the shortcut.

### How it works

The application consists of two components:

| Component | Purpose |
| --- | --- |
| Torrent Studio ELF | Runs the backend and serves the web interface on port 6800. |
| Torrent Studio PKG | Installs the home-screen shortcut that opens that web interface. |

1. Start the v0.4 ELF using your existing compatible homebrew payload loader.
2. Install the new launcher PKG using your existing compatible package installer.
3. Open the **Media** tab on the PS5 and select **PS5 Torrent Studio**.
4. The tile opens the local web interface at `http://127.0.0.1:6800/`.

From a PC or phone on the same local network, use `http://PS5-IP:6800/`, substituting your console's actual local IP address. The launcher does not start the ELF itself; the backend must be running for the web interface to respond. After a console restart, start the backend again as needed.

## Existing features

- Dark blue web dashboard.
- Download management and authentication.
- Nested file and folder navigation.
- Internal and detected USB storage browsing.
- Custom download destinations and folder creation.

## Downloads

**Latest release: [v0.4.0 — Media Launcher](https://github.com/Yadda02/PS5-Torrent-Studio/releases/tag/v0.4.0)**

- [ps5-torrent-studio-v0.4.elf](https://github.com/Yadda02/PS5-Torrent-Studio/releases/download/v0.4.0/ps5-torrent-studio-v0.4.elf) — backend
- [ps5-torrent-studio-launcher.pkg](https://github.com/Yadda02/PS5-Torrent-Studio/releases/download/v0.4.0/ps5-torrent-studio-launcher.pkg) — Media tab shortcut

SHA-256 checksums are provided in the release notes. The previous v0.3.0 release remains available from the [Releases page](https://github.com/Yadda02/PS5-Torrent-Studio/releases).

## Compatibility

Development target: PS5 firmware 13.42 in a compatible homebrew environment. The new launcher was reported working on the developer's console; other firmware and homebrew combinations have not been tested. Use only files and content that you have permission to download, and keep the web service on a trusted local network.
