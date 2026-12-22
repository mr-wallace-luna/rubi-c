# Rubic-A Security Policy

Rubic-A is currently in the **v1.0-alpha** phase.
---

## Known Limitations and Design Restrictions (v1.0-alpha)

These are **actual, documented** limitations of the current design. They are not hidden flaws; they are explicitly stated so that any user or auditor is aware of them before using the software.

### 1. `obfuscate_name`: Loss of original name for long inputs
- In `name_obfus.cpp`, if the Base64-obfuscated name exceeds 251 characters, it is truncated using `base64_name.resize(251)`.
- Extremely long filenames will lose data during the obfuscation process.
- While not critical for standard filenames, this is a genuine format limitation.

### 2. Device Binding (`machine-id` / `hostname`): Single-device constraint
- The system key derivation function `Crypto::get_system_key` combines the `hostname` and `machine-id`.
- Consequence: **User credentials and system-bound keys are tied to that specific machine/installation.** If you move the files to another device, clone the VM, change the `hostname`, or regenerate `/etc/machine-id`, decryption will fail.
- Intended use: **Decryption must occur on the same device where the data was created**, unless the environment is explicitly migrated.
- `NameKeyMgr` also employs system binding (`RUBIC_CIPHER_SECURE_V2_` + `uid` via PBKDF2).

### 3. `KMACProc`: Fallback chain without algorithm ID in the header
- `KMACProc` attempts the following sequence: `KMAC-256(512)`, followed by `HMAC(SHA-3(512))`, and finally `HMAC(SHA-512)`. - `EncUnitHdr` **does not store which MAC algorithm was used**.
- Risk: If a disk is encrypted in an environment using KMAC and an attempt is made to verify it in another environment where Botan falls back to HMAC, `verify()` may fail, even if the master key is correct.
- Future plan: Remove the other options, keeping only KMAC as the sole method.

### 4. `.tmp` files during decryption
- When decrypting files/directories, a `.tmp` file is written to the same directory before an atomic `rename()` operation.
- In the event of a controlled failure, this file is deleted; however, if the process terminates abruptly (e.g., due to a power outage or a `kill -9` command), a `.tmp` file containing plaintext may remain on the disk.
- Mitigation: Manually delete any leftover `.tmp` files and ensure the directory has restrictive permissions.

### 6. No automated tests or CI in place yet
