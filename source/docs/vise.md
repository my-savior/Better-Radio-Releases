# Reviewing Better Radio alongside VISE

This page connects a player-visible compatibility problem to the exact decision code in our D2.3 test build. Our goal is to keep phone apps working even if that means using a stock icon for our station.

## What to read

1. [Startup order](../startup/order.rs) contains the decision code we tested. Read `snapshot`, `admit` and `Final::check` in that order. The module accepts observations through a trait. It never loads a mod, claims an image slot or consumes a phone event.
2. [Tests and classifier](../startup/review.rs) show how we distinguish a missing host, a disabled entry, an ambiguous state and a host that might still be starting. An observed active host takes precedence over the disk hint. Existing installation, title and station checks remain independent.
3. [Wheel consumer](../wheel/fixture.cpp) includes a phone focus regression. A skipped frame can leave the previous text readable. Retiring the binding when the phone takes focus prevents that old reply from appearing after the wheel reopens. The test supplies that notification itself.

## Run without the game

Run `cd source` from the repository root. On a 64-bit target with Rust 1.85 or later, compile the test as a standalone crate. No Cargo registry or dependencies are needed.

```powershell
rustc --edition=2024 --test -D warnings startup/review.rs -o startup-check.exe
./startup-check.exe
```

Five tests exercise both arrival orders, a host appearing during station validation, startup without an active host, cancellation after a changed observation, and timeouts. The toy clock counts wait steps. The station callback counts checks, not activations. Two checks are allowed after a late arrival. There may be at most one activation.

Run the [C11 and C++20 test](../README.md#optional-native-example) separately. Its focus line should report `stale_without_retirement=1 stale_after_retirement=0`. A host that cannot notify the final owner of a view change cannot rely on this guarantee.

## What we observed

On Continued Workshop with stock VISE 1.2.1, our test build waited for the host to publish its UI before starting the radio. In that setup the radio played, and the PhoneKit app and other tested phone apps appeared. We did not change VISE or require a launcher change. The tests above simulate both startup orders. Our play sessions do not establish that every combination works.

Our station still uses a fallback icon. A title lookup and an artist lookup may straddle a track change. Seeing those lookups in a log does not establish what the wheel displayed. We want a supported way to read a private image and a single revision of both fields for an existing station and request another read of just that row.

The [VISE radio guide](https://github.com/letilav0/VISE/blob/v1.2.1/docs/ui/radio.md) describes the distinction between the published station and the parsed table. This is why the test does not add a second station through the public API. [Issue 520](https://github.com/letilav0/VISE/issues/520) provides historical context for the phone problem. No VISE or PhoneKit implementation is included here.

See [source provenance](../NOTICE.md) for what was extracted and what is simulated.
