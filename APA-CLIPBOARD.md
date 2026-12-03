# Optional macOS clipboard server profile

This fork supports the APA File Manager read-only clipboard bridge. Compile the
core C library with `APA_CLIPBOARD_BRIDGE` to enable this opt-in profile:

- Bind the TCP listener exclusively to IPv4 loopback.
- Limit accepted contexts to four and reject file descriptors above FD_SETSIZE.
- Apply global queued-reply backpressure (stop accepting input at 2 MiB queued).
- Release the application's per-context state during server shutdown.

Without this define, the upstream listener and server behavior are retained;
PS2/IOP and other existing users do not implicitly receive the clipboard profile.
The application still owns authentication, selected-node authorization, read-only
callbacks, and its hard limits on individual reads, response buffers and metadata.
No file contents are staged by this profile.

`include/module.modulemap` exposes the public core C API as `CSMB2` to SwiftPM.
All existing library copyright and LGPL license terms remain unchanged.

Native CMake build/check example (tests run on the target macOS computer):

```
cmake -S . -B build-apa -DBUILD_SHARED_LIBS=OFF \
  -DENABLE_LIBDCERPC=OFF -DENABLE_LIBKRB5=OFF -DENABLE_GSSAPI=OFF \
  -DCMAKE_C_FLAGS=-DAPA_CLIPBOARD_BRIDGE
cmake --build build-apa --target smb2
```
