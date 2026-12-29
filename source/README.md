# Better Radio Compatibility

[简体中文](README.zh-CN.md) · [Interop scenarios](docs/interop.md) · [How to contribute](CONTRIBUTING.md) · [Source provenance](NOTICE.md)

Better Radio adds a separate station for offline single-player use. Players can listen to playlists and follow synced lyrics. This directory lets other mod authors review how we handle shared UI resources.

**Using VISE?** Read the [D2.3 startup code](startup/order.rs), [run the five tests](docs/vise.md), or inspect the [phone focus regression](wheel/fixture.cpp). The compatibility build still uses a fallback station icon.

Other starting points include the [native wheel fixture](wheel/fixture.cpp), the [optional phone app example](tests/coexistence.py), or the two diagnostic readers from Better Radio Manager 2.0.9.

**Scope.** The `source/` directory includes the D2.3 startup decisions, diagnostic readers and interoperability tests. The full radio, game integration, music providers, artwork and signing system are outside its scope. [2.x downloads](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v2.0.12) · [Legacy 1.x downloads](https://github.com/my-savior/Better-Radio-Releases/releases/latest) · [All releases](https://github.com/my-savior/Better-Radio-Releases/releases)

## Run a check

All inputs are synthetic. No game, account, mod installation, SDK, network access or real logs are required. From the repository root, run `cd source` once. Run the commands below from that directory.

| Question | Command | Expected result |
| --- | --- | --- |
| Can a later app displace an icon, or a stale track survive a reset? | `python -I -B tests/coexistence.py` | Four tests pass with Python 3.9+ on any platform |
| Which loader and listener signals are meaningful? | `pwsh -NoProfile -File ./test.ps1` | 39 checks pass with PowerShell 7 on Windows x64 |

The Python examples model a design choice. They do not run VISE, PhoneKit or the game. The Windows check compiles the two C# readers **in memory** and supplies lines directly. It uses Windows path semantics.

## What the code can tell you

- [LoaderEvidence45](src/LoaderEvidence45.cs) recognizes a narrow historical log format within one caller-selected play interval. A recognized pair can yield `vise.co_loaded` in either order. The reader expects `BetterRadio-GameAudio.dll`. A line for `BetterRadio-VI.dll` alone cannot establish that result. `unknown` is inconclusive.
- [ListenerEvidence45](src/ListenerEvidence45.cs) reduces scoped station samples to observations. It compares counters only across suitable consecutive samples. A delivered icon can coexist with zero new writes. Neither proves audible output.
- [Model tests](tests/coexistence.py) exercise an optional app that yields its slot and a final consumer that rejects outdated metadata. They describe desired behavior. See [assumptions and limits](docs/interop.md) before citing the results.

A useful report includes a version tuple, what changed when the radio was enabled, and which checks were run. Please leave private paths, account details and full logs out of public reports.

## Optional native example

The [C11 provider](wheel/owner.c) and [C++20 consumer](wheel/fixture.cpp) illustrate the last read before presentation. The [row types](wheel/row.h) belong to this example. They make no changes to any host ABI. With CMake 3.24+ and a C11/C++20 toolchain, run from `source/` on Windows x64 with Visual Studio 2022.

```powershell
cmake -S wheel -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug -V --no-tests=error
cmake --build build --config Release
ctest --test-dir build -C Release -V --no-tests=error
```

CTest uses the `synthetic` argument and generates its own pixels. Each of two delivery strategies tries 840 orderings. In 504 the final read follows both track changes. Compare the counts for same-call delivery and the next eligible draw. A later correct draw is permitted, a stale pair is never permitted. The expected final line is `PASS synthetic=1 live=0`.

## License

Copyright © 2026 Better Radio contributors. [AGPL-3.0-only](LICENSE) applies to the code and documentation in `source/`. Other projects retain their own terms. See [NOTICE](NOTICE.md) for scope.
