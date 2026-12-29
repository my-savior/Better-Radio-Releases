# SPDX-FileCopyrightText: 2026 Better Radio contributors
# SPDX-License-Identifier: AGPL-3.0-only
"""Offline counterexamples. No import of a mod, SDK, game, or player data."""
from itertools import product
import unittest

def roster(candidates, limit):
    """Distinct ASCII IDs already eligible. All registrations succeed."""
    return sorted(candidates)[:limit]

def with_optional_app(existing, app, limit):
    """Counterfactual policy. Only the optional app may yield."""
    initial = roster(existing, limit)
    proposed = roster([*existing, app], limit)
    return proposed if set(initial).issubset(proposed) else initial

class PhoneKit(unittest.TestCase):
    def test_late_install(self):
        # Seven other apps, then BR, then one new app. Re-discover at startup.
        before = ["calendar", "camera", "dial", "mail", "map", "notes", "wallet"]
        optional = "br-phone"
        self.assertEqual(len(roster(before + [optional], 8)), 8)
        for new_app, omitted in [("store", "wallet"), ("weather", "weather")]:
            after = before + [new_app]
            baseline = roster(after, 8)
            ordinary = roster(after + [optional], 8)
            self.assertEqual(set(baseline)-set(ordinary), {omitted})
            self.assertEqual(with_optional_app(after, optional, 8), baseline)
            print("PhoneKit model: added", new_app, "-> ordinary cutoff drops", omitted)

    def test_capacity_and_order(self):
        for n in range(11):
            apps = ["id%02d" % (i*2+1) for i in range(n)]
            for limit, pos in product(range(9), range(n+1)):
                br = "id%02d" % (pos*2)
                base = roster(apps, limit)
                for ids in (apps, apps[::-1]):
                    result = with_optional_app(ids, br, limit)
                    self.assertEqual([i for i in result if i != br], base)
                    self.assertEqual(br in result, n < limit)
                    self.assertLessEqual(len(result), limit)

class Wheel:
    """The model assumes an authoritative generation at the final consumer."""
    def __init__(self):
        self.reset()

    def reset(self):
        self.epoch = getattr(self, "epoch", 0) + 1
        self.row = None

    def change(self, title, artist):
        self.reset()
        self.row = (title, artist)
        return self.epoch, self.row

    def consume(self, pending):
        if pending is None or self.row is None:
            return None
        epoch, row = pending
        return row if epoch == self.epoch and row == self.row else None

class VISE(unittest.TestCase):
    def test_final_use(self):
        for event in ("track", "route", "close", "same-text-replay"):
            w = Wheel()
            pending = w.change("A", "One")
            self.assertEqual(w.consume(pending), ("A", "One"))
            # Change *after* validation but before presentation.
            if event == "track":
                current = w.change("B", "Two")
                self.assertEqual(w.consume(current), ("B", "Two"))
                self.assertIsNone(w.consume((current[0], ("B", "One"))))
            elif event == "same-text-replay":
                current = w.change("A", "One")
                self.assertEqual(current[1], pending[1])
                self.assertIsNotNone(w.consume(current))
            else:
                w.reset()
            self.assertIsNone(w.consume(pending))
            print("Wheel model:", event, "-> stale row rejected at presentation")

    def test_polling_cannot_observe_an_intermediate_reset(self):
        w = Wheel()
        before = w.change("A", "One")
        w.reset()
        after = w.change("A", "One")
        self.assertEqual(before[1], after[1])
        self.assertNotEqual(before[0], after[0])
        self.assertIsNone(w.consume(before))

if __name__ == "__main__":
    unittest.main(verbosity=2)
