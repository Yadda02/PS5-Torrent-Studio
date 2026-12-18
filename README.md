# PS5 Torrent Studio - v0.4 diagnostic branch

This experimental source update is for the existing Torrent Studio homebrew service on the owner's PS5. It preserves authentication for LAN connections; the console loopback UI attempts automatic unlocking. Installer logging records errors to `/data/ps5-torrent-studio/installer.log`.

The source archive contains the complete main service and launcher source, including their applicable licenses and build notes. The GitHub Actions workflow builds the PS5 ELF payloads using the PS5 Payload SDK v0.43 and LLVM 19. This release is not yet validated on real PS5 hardware. The installer reports the original registration operation, without guaranteeing that a Media tile appears.

Download the workflow artifact after a successful build. Do not overwrite your working payload until a manual test succeeds. Do not expose RPC port 6800 to untrusted networks.

**Old v0.2 binary remains unchanged.** No source or binary from HearBridge is included.
