# ZAKO PS4 Auto Host — v1.3.0

A separate bilingual launcher under `/host/`; existing site root files are untouched.

## Behaviour
- No manual firmware picker.
- One explicit action opens the maintained upstream WebKitty host, which documents automatic console/firmware detection and automatic exploit-chain selection.
- Service worker caches only this ZAKO launcher shell.
- Shows connection state and links to GitHub Releases for update notices.
- Arabic / English UI.

## Critical offline limitation
This launcher does **not** contain WebKitty's exploit engine, firmware-specific manifests, kernel exploit files, or payloads. Its offline cache only keeps the ZAKO page available. The jailbreak engine still needs the upstream host online. For a genuinely offline host, deploy the complete upstream WebKitty repository and its firmware-specific assets on a local web server compatible with the PS4 browser, then test each firmware route. This project intentionally does not copy or repackage exploit binaries.

## Verified upstream compatibility (upstream README)
- 4.50–5.07: Have A Bad Time / Stack Uninitialized Read + BPF Double Free
- 6.70–6.72: Bad Hoist + sleirsgoevy's kexploit
- 7.00–9.60: PSFree + Lapse
- 7.00–11.02: CSSFontFace + Lapse
- 9.00–11.02: CSSFontFace + Netctrl
- 9.00–12.02: Wobkot (Slopkit) + Lapse
- 10.00–12.02: Slopkit + Lapse
- 12.50–13.00: Slopkit + Netctrl
- 12.50–13.52: Slopkit + Relapse
- 14.00–14.02: Slopkit + Afterglow

No claim is made for 4.00–4.49 or other unlisted firmware versions.

## Updates
Publish tagged releases in this repository. The launcher checks GitHub's latest-release endpoint when online and displays the release link. Customers can refresh the page to receive updated service-worker assets. Telegram is not configured because no official ZAKO channel URL was supplied; do not invent one.

## Attribution and licensing
This is a ZAKO-authored launcher and does not include upstream exploit code. WebKitty is a separate project by ArabPixel and contributors, licensed AGPL-3.0-or-later. If WebKitty source is incorporated or modified in a future build, retain its license, notices, attribution, and corresponding-source obligations.

Upstream:
- https://github.com/ArabPixel/WebKitty
- https://webkitty.arabpixel.net/
