# Two cases for maintainers

The [four tests](../tests/coexistence.py) are small independent models. Both questions concern what a player sees **after** an earlier successful operation. They can be discussed without reproducing an entire game installation.

## 1. VISE and the native radio wheel

[VISE issue 520](https://github.com/letilav0/VISE/issues/520) reports Gallery30 disappearing with Better Radio enabled on an older setup, including Vodka 0.9.1 and VISE 0.9.10. The report distinguished the grid from app events and other UI capabilities. That historical observation does not establish a cause or a failure in newer versions.

Better Radio aims to retain the original stations, display one additional station with its own artwork, and update title and artist together without using a phone app slot. The [v1.2.0 radio interface](https://github.com/letilav0/VISE/blob/bfa75e3b29f73e7f7b43ed05271ce52b6970d03d/docs/ui/radio.md) describes replacement of a stock slot. We would like to know whether an existing supported path can serve an independently owned row.

The [maintainer's reply](https://github.com/letilav0/VISE/issues/520#issuecomment-8133396901) reports a fix in 1.1.0. The independent row question below is separate from that report.

**Repeatable edge case.** Prepare row A, validate it, then change tracks immediately before display. An old pending row must not overwrite B. Closing the wheel, changing routes, or retiring and recreating A with identical text must also invalidate the old request. The example assumes the consumer can check a generation supplied by the owner. Equal strings alone cannot reveal a reset between polls.

See the [standalone C11/C++20 test](../wheel/fixture.cpp) for two track changes with early reads, late replies and a final synchronous read. It assumes one serialized owner and a subsequent eligible draw. It cannot prove that a game host provides either.

**What would settle it.** Can the final consumer re-read or reject a single station's row before presentation? Who owns the invalidation signal? If an existing interface suffices, we can adapt on our side. This model does not presume an API addition or establish a link between stale rows and issue 520.

## 2. PhoneKit and an optional radio app

The optional companion app is separate from the radio itself. In the [v0.3.0 host](https://github.com/dazacode/phone-kit/blob/8ded167e6340abed766a6d889d04c55be59a12c8/host/src/apps.rs#L88-L112) and [runtime](https://github.com/dazacode/phone-kit/blob/8ded167e6340abed766a6d889d04c55be59a12c8/mod/dazacode.phone-kit/scripts/phone_kit_runtime.luau), discovery order and successful registration limits both matter. The following example assumes eight available tiles, distinct eligible ASCII IDs and successful registration. It makes no claim about the total capacity of every VISE version.

| Start with seven other apps including `wallet`, then add `br-phone` | After discovery, if BR competes normally | Desired result |
| --- | --- | --- |
| Install `store` and restart | `wallet` falls outside the first eight | All eight non-BR apps remain, BR yields |
| Install `weather` and restart | `weather` falls outside the first eight | All eight non-BR apps remain, BR yields |

The model compares the other apps in order against a run with BR absent. It assumes complete knowledge at discovery. It cannot protect a later registration in a different system or prove that a visible tile accepts input.

**What would settle it.** Can an optional app defer to regular apps at each discovery without modifying the shared runtime? If the answer is no, we can keep our integration out of the phone grid until there is a supported way to yield.

## Real-world validation still needed

| Check | Compare |
| --- | --- |
| Startup | VISE alone with a phone app, BR alone, then both natural orders where observable |
| Phone | Existing tiles, selection, events, return with B, put the phone away while open, reopen and switch apps |
| Wheel | Stock stations preserved, BR artwork, current title and artist after rapid changes and a reopen |
| Sound | One output during selection and switching, no duplicate playback |

Record versions and observations separately for each run. No real game, VISE or PhoneKit was launched by these tests.
