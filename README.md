# DXL-Updater

Windows x64 C++20 starter for updating a DLL used by your own loader.

> **Security status:** this is a starter scaffold, not a production updater. It downloads nothing and modifies no files yet. The install path is intentionally fail-closed until signed-manifest verification, publisher pinning, and rollback/health checks are implemented and tested.

## Planned security model

- HTTPS only; certificate validation must remain enabled.
- Signed manifest (recommended: Ed25519, with public key pinned in the updater).
- SHA-256 digest of the downloaded DLL.
- Authenticode validation against an explicitly pinned publisher certificate.
- Strict host/redirect allowlist and a hard download-size limit.
- Stage beside the target, retain a backup, and roll back if post-update health checks fail.

A SHA-256 hash in an unsigned manifest is not sufficient: an attacker able to replace both the manifest and DLL can also replace the hash.

## Build (Visual Studio 2022)

Requirements: Visual Studio 2022 with **Desktop development with C++**, CMake 3.24+, and vcpkg.

```powershell
vcpkg install curl:x64-windows nlohmann-json:x64-windows
cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
```

Open this folder in Visual Studio 2022 using **File → Open → Folder**.

## Current status

- CLI argument validation: implemented.
- SHA-256 helper using Windows CNG: implemented.
- Authenticode trust-chain check: implemented, but publisher pinning is still TODO.
- HTTPS download, signed manifest verification, safe replacement, rollback, and health check: TODO.
- Update installation is disabled by design.

See `docs/SECURITY.md` before enabling installation.
