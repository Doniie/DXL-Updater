# Release workflow (planned)

1. Build and test the DLL.
2. Sign the DLL with your code-signing certificate.
3. Calculate its SHA-256 digest.
4. Create a versioned manifest containing version, filename, HTTPS download URL, and SHA-256.
5. Sign the exact manifest bytes with the offline Ed25519 private key.
6. Publish the DLL, manifest, and detached signature as GitHub Release assets.
7. Keep the signing private key outside GitHub source control.

The current starter does not yet fetch or install releases.
