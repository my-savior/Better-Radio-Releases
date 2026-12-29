// SPDX-FileCopyrightText: 2026 Better Radio contributors
// SPDX-License-Identifier: AGPL-3.0-only
//! Offline tests for the actual D2.3 startup decision code.
//! The source never sees a process or a file. All observation values are invented.
pub mod order;
use order::{Clock, Final, Inactive, Path, Problem, Result, Seen, Source};
use std::time::Duration;

#[derive(Debug,PartialEq,Eq)]
pub enum Intention { Ordinary, Parked, Residue, Pending, Ambiguous }

pub fn classify(core:bool,proxy:bool,parked:bool,loader:bool)->Intention {
    use Intention::*;
    if loader || (proxy && core) { return Pending }
    if proxy && parked { return Ambiguous }
    if parked { return Parked }
    if core { return Residue }
    // A proxy by itself can be an unrelated controller provider.
    Ordinary
}

struct Script(std::vec::IntoIter<Seen>);
impl Source for Script {
    fn observe(&mut self) -> Result<Seen> {
        Ok(self.0.next().expect("unexpected extra sample"))
    }
}
struct Budget(u64);
impl Clock for Budget {
    fn remaining(&self) -> Duration { Duration::from_millis(self.0) }
    fn yield_worker(&mut self, _: Duration) { self.0 = self.0.saturating_sub(1) }
}

fn published(tick: u64) -> Seen {
    Seen::Published { owner: 1, context: 9, tick: Some(tick) }
}

// An accepted check only prepares data. A final check precedes activation.
fn schedule(readings: &[Seen], budget: u64, allow: bool, valid_station: bool)
    -> (Result<Path>, usize, usize)
{
    let mut source = Final::new(Script(readings.to_vec().into_iter()));
    let mut clock = Budget(budget);
    let mut checks = 0;
    let mut starts = 0;
    let result = order::admit(Some(&mut source), &mut clock, || allow, || {
        checks += 1;
        valid_station.then_some(())
    }).and_then(|(path, ())| {
        source.check(&clock)?;
        starts += 1;
        Ok(path)
    });
    (result, checks, starts)
}

#[test]
fn both_orders_start_once() {
    let p = published(8);
    for trace in [
        vec![p, p, p, p],
        vec![Seen::Candidate, Seen::Waiting(1), p, p, p, published(9)],
        vec![Seen::Plain, Seen::Candidate, p, p, p, p],
    ] {
        assert_eq!(schedule(&trace, 8, true, true), (Ok(Path::AfterVise), 1, 1));
    }
    let late = [Seen::Plain, Seen::Plain, p, p, p, p, p];
    assert_eq!(schedule(&late, 8, true, true), (Ok(Path::AfterVise), 2, 1));
}

#[test]
fn unchanged_absent_and_inactive_inputs_do_not_wait() {
    let stamp = Some((1, 2, 3));
    for (s, path) in [
        (Seen::Plain, Path::NoLocalCandidate),
        (Seen::Inactive(Inactive { core: stamp, off: stamp }), Path::Disabled),
        (Seen::Inactive(Inactive { core: stamp, off: None }), Path::NoEntry),
    ] {
        assert_eq!(schedule(&[s; 4], 1, true, true), (Ok(path), 1, 1));
    }
}

#[test]
fn an_unready_or_changed_host_cannot_publish() {
    let p = published(8);
    let q = Seen::Published { owner: 2, context: 9, tick: Some(9) };
    let different = Seen::Published { owner: 1, context: 10, tick: Some(9) };
    for invalid in [Seen::Plain, Seen::Candidate, q, different, published(7)] {
        assert_eq!(schedule(&[p, p, p, invalid], 8, true, true), (Err(Problem::Changed), 1, 0));
    }
    assert_eq!(schedule(&[Seen::Waiting(1), q], 8, true, true), (Err(Problem::Changed), 0, 0));
    assert_eq!(schedule(&[Seen::Candidate; 3], 3, true, true), (Err(Problem::Deadline), 0, 0));
    assert_eq!(schedule(&[p], 1, false, true), (Err(Problem::Rejected), 0, 0));
    assert_eq!(schedule(&[p, p], 1, true, false), (Err(Problem::Station), 1, 0));
}

#[test]
fn core_and_ui_header_must_agree() {
    let snapshot = |available: u32, changed: bool| {
        let mut reads = 0;
        order::snapshot(1, 22, |core| {
            reads += 1;
            core.state = 2;
            core.title = if changed && reads > 1 { 23 } else { 22 };
            core.tick = 8;
            1
        }, |ui| {
            ui.context = 9;
            ui.version = 1;
            ui.available = available;
            1
        })
    };
    assert_eq!(snapshot(1, false), Ok(published(8)));
    assert_eq!(snapshot(0, false), Ok(Seen::Waiting(1)));
    assert_eq!(snapshot(2, false), Err(Problem::InvalidSnapshot));
    assert_eq!(snapshot(1, true), Err(Problem::Ownership));
}

#[test]
fn disk_intent_is_only_a_hint() {
    use Intention::*;
    assert_eq!(classify(false, false, false, false), Ordinary);
    assert_eq!(classify(true, false, false, false), Residue);
    assert_eq!(classify(true, false, true, false), Parked);
    assert_eq!(classify(false, true, true, false), Ambiguous);
    assert_eq!(classify(true, true, false, false), Pending);
    assert_eq!(classify(true, false, true, true), Pending);
}
