# Security Policy

## Reporting a Vulnerability

If you discover a security vulnerability in NovaRoot, please report it responsibly.

### How to Report

1. **Do NOT** open a public GitHub issue for security vulnerabilities.
2. Email security concerns to: **security@novaroot.dev** (or send a private message via GitHub).
3. Include the following in your report:
   - Description of the vulnerability
   - Steps to reproduce
   - Affected components (kernel module, novad, manager app)
   - Potential impact
   - Suggested fix (if any)

### Response Timeline

- **Acknowledgment**: Within 48 hours
- **Initial Assessment**: Within 7 days
- **Fix or Mitigation**: Depends on severity (critical fixes prioritized)

## Security Measures

NovaRoot implements several security measures:

- **APK signature verification** — Manager app is verified by kernel via APK Signature Scheme v2
- **SELinux enforcement** — Custom SELinux domain (`u:r:nova:s0`) for root processes
- **UAPI version matching** — Kernel and userspace ABI versions are verified at runtime
- **Process marking** — Root processes are tracked via kernel marks
- **Safe mode** — Modules can be disabled via safe mode boot
- **No-new-privs** — Processes can opt-out of root escalation

## Scope

The following are **in scope** for security reports:

- Kernel module vulnerabilities (privilege escalation, SELinux bypass)
- Userspace daemon vulnerabilities (novad, novainit)
- Manager app vulnerabilities (JNI, IPC)
- Boot image patching issues

The following are **out of scope**:

- Issues requiring physical access to an unlocked device
- Social engineering attacks
- Issues in third-party dependencies (report upstream)
