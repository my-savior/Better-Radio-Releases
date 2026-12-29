# Source provenance

Copyright © 2026 Better Radio contributors  
SPDX-License-Identifier: AGPL-3.0-only

The compatibility project in `source/` is distributed under the GNU Affero General Public License, version 3 only, without warranty. See [LICENSE](LICENSE) for the full terms. The license document itself retains the Free Software Foundation's notice.

## Better Radio D2.3 startup and compatibility work

Published under the license in this directory by Better Radio contributors. [order.rs](startup/order.rs) is the startup decision module from our D2.3 compatibility test build, extracted on 2026-12-30. Its original SHA-256 is `e1bc71dff0a36256e116bb51568e44d5ca6927f574424aa61d37bde5edb1e415`. It contains only Rust code written for Better Radio. The input traits make it possible to test startup without shipping a reader for installed modules.

[review.rs](startup/review.rs) contains the original `Intention` and `classify` block and new offline tests. The extension to [fixture.cpp](wheel/fixture.cpp) uses the existing standalone provider. Neither test loads a game or plugin. The VISE documentation is linked for context. No VISE or PhoneKit source is redistributed here.

## Extracts from Better Radio Manager 2.0.9

Extracted on 2026-12-28. Both readers keep their original class names and behavior. We added SPDX headers, removed the UTF-8 BOM where present and normalized line endings. The hashes below identify the **original full source inputs** before extraction.

| Original file | Portion included | SHA-256 |
| --- | --- | --- |
| LoaderEvidence45.cs | Complete file, lines 1–74 | `ad08bc1f141b34867d5071dc174cf9f0b3823a2e66b357b09d051457bc1431ea` |
| ListenerEvidence45.cs | Lines 1–87, through the end of the reader. File discovery and other classes omitted | `676d2d0d0a98c16575840bfa55f29607f2059f6c65c4531504fa7f57fc36370d` |

The [wheel fixture](wheel/CMakeLists.txt), including its two headers and C and C++ files, comes from Better Radio's own standalone compatibility research. The original example dates to 2026-12-28. On 2026-12-30 we added a focus regression to fixture.cpp. Its C implementation and interface are unchanged. They are covered by the license above. The Python and reader tests, PowerShell entry point and explanatory documents were written for this compatibility project.

These files are sufficient to run this project's checks. They are **not** the corresponding source for the full [Better Radio release](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v2.0.9) or the independent music client.

## Acknowledgments

Thanks to the [Gallery30 author](https://github.com/letilav0/VISE/issues/520) for reporting a reproducible difference in phone behavior, and to [VISE](https://github.com/letilav0/VISE) and [PhoneKit](https://github.com/dazacode/phone-kit) for their public interfaces and documentation. The examples use original synthetic inputs. No upstream implementation, game files, assets, recordings or user logs are included. Names identify the systems being discussed and imply no endorsement.
