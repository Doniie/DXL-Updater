# Security checklist before production

This repository is intentionally fail-closed. Do not remove the disabled-install guard until every item below is implemented and tested.

- [ ] Fetch manifest and DLL only over HTTPS with TLS verification enabled.
- [ ] Enforce exact host allowlists and validate every redirect destination.
- [ ] Enforce a hard byte limit while streaming; do not trust Content-Length alone.
- [ ] Verify a detached Ed25519 signature over the exact manifest bytes using a pinned public key. Keep the private key out of this repository.
- [ ] Strictly validate JSON schema, version format, filename, and destination path.
- [ ] Compare the downloaded file's SHA-256 with the signed manifest.
- [ ] Verify Authenticode and compare the signer certificate thumbprint/public-key pin to the expected publisher. WinVerifyTrust success alone trusts any publisher accepted by Windows.
- [ ] Reject reparse-point/symlink path tricks and use restrictive file permissions.
- [ ] Stage on the same volume as the destination.
- [ ] Keep a backup and durable recovery journal until a post-update health check passes.
- [ ] Roll back on replacement failure or health-check failure.
- [ ] Test corrupted manifests, invalid signatures, hash mismatches, redirect attacks, oversized downloads, interrupted downloads, locked DLLs, and rollback.

Never embed the private signing key or a PFX password in the updater or public repository.
