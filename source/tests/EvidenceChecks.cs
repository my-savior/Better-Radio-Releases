// SPDX-FileCopyrightText: 2026 Better Radio contributors
// SPDX-License-Identifier: AGPL-3.0-only

using System;
using System.Globalization;
using System.Linq;

public static class RadioEvidenceChecks {
    const long Start = 1704067200000L;
    const string Host = @"X:\Fixture";
    const string BR = "betterradio-gameaudio";
    static int count;
    static void Expect(bool ok, string test) {
        if (!ok) throw new InvalidOperationException(test);
        ++count;
    }
    static string Line(string name, string host = Host, string runner = "vodka") {
        return "2024-01-01T00:00:01Z INFO " + runner +
            "::mods: mod loaded mod_name=" + name + " path=" + host + @"\mods\" + name + ".dll";
    }
    static void Loads() {
        string a = Line(BR), v = Line("vise_core");
        string[] names;
        foreach (bool first in new[] {true, false}) {
            var log = new LoaderEvidence45(Host, Start, true);
            log.Observe(first ? a : v, Start+1000);
            Expect(log.Summary(out names) == "unknown", "one event");
            log.Observe(first ? v : a, Start+1000);
            log.Observe(v, Start+1000);
            Expect(log.Summary(out names) == "vise.co_loaded", "both orders");
            Expect(names.SequenceEqual(new[] {BR+".dll","vise_core.dll"}), "filenames, sorted and unique");
            log.Observe("[launcher] Play", Start+2000);
            log.Observe(a, Start+2000);
            log.Observe(v, Start+2000);
            Expect(log.Summary(out names) == "unknown" && names.Length == 0, "retired reader");
        }
        foreach (var row in new[] {
            Line("vise_core", Host+"2"), Line("vise_core", Host, "larp"),
            v.Replace("00:00:01", "00:00:03"), v.Replace("2024", "2023"),
            v.Replace("INFO", "WARN"), v.Replace("vise_core.dll", "other.dll"),
            v.Replace(@"\mods\", @"\other\"), v.Replace(Host,Host+"\u001b[31m"),
            "mod loaded vise_core", v + new string('z', 4609), Line("unlisted"),
            Line("vise_core", Host+@"\mods\..")
        }) {
            var log = new LoaderEvidence45(Host, Start, true);
            log.Observe(a, Start+2000);
            log.Observe(row, Start+2000);
            Expect(log.Summary(out names) == "unknown", "unrelated event " + count);
        }
        var only = new LoaderEvidence45(Host, Start, true);
        only.Observe(v, Start+2000);
        only.Observe(Line("BetterRadio-VI"), Start+2000);
        Expect(only.Summary(out names) == "unknown" && names.Length == 0, "no alternate DLL inference");
        var bin = new LoaderEvidence45(Host+@"\bin", Start, false);
        bin.Observe(Line(BR, Host, "larp"), Start+1000);
        bin.Observe(Line("vise_loader", Host, "larp"), Start+1000);
        Expect(bin.Summary(out names) == "unknown", "radio outside selected bin");
        bin.Observe(Line(BR,Host+@"\bin","larp"), Start+1000);
        Expect(bin.Summary(out names) == "vise.co_loaded", "sibling mod in outer larp directory");
    }
    static string Row(long t, int writes, int signals, int flags=4099, int world=1, int slot=1) {
        return string.Format(CultureInfo.InvariantCulture,
            "station11 utc={0} at={1} flags={2} abi=11 code=1 slot={3} write={4} signal={5} served=2 max_us=8 worlds={6}/2 state=Local",
            Start+t, t, flags, slot, writes, signals, world);
    }
    static void Listener() {
        const string begin = "listener station-18 begin 100";
        var log = new ListenerEvidence45();
        Expect(log.Observe(Row(200,0,0)) == null, "unscoped data");
        log.Observe(begin);
        var s = log.Observe(Row(201,3,5));
        Expect(s.LocalSelection == true && s.WriteDelta == null && s.SignalDelta == null, "anchor");
        s = log.Observe(Row(202,5,8));
        Expect(s.WriteDelta == 2 && s.SignalDelta == 3, "same route");
        s = log.Observe(Row(203,5,8));
        Expect(s.IconServed == 2 && s.WriteDelta == 0 && s.SignalDelta == 0, "art does not imply audio");
        s = log.Observe(Row(204,5,8,4099+256));
        Expect(s.RouteConflict && s.LocalSelection == null && s.WriteDelta == null, "route conflict");
        Expect(log.Observe(Row(205,6,10)).SignalDelta == null, "after conflict");
        foreach (string changed in new[] {
            Row(206,7,11,world:2), Row(206,7,11,slot:2), Row(206,0,11),
            Row(206,7,0), Row(7206,7,11)
        }) {
            log.Reset();
            log.Observe(begin);
            log.Observe(Row(205,6,10));
            s = log.Observe(changed);
            Expect(s.WriteDelta == null && s.SignalDelta == null, "different window " + count);
        }
        log.Reset();
        log.Observe(begin);
        log.Observe(Row(300,1,1));
        Expect(log.Observe(Row(301,2,2)+" slot=1")==null, "duplicate field");
        Expect(log.Observe(Row(302,3,3)).WriteDelta==null, "malformed predecessor");
        log.Observe("station11 connected at=303");
        Expect(log.Observe(Row(304,4,4)).SignalDelta==null, "reconnect");
        Expect(log.Observe(Row(303,5,5))==null, "time reversal");
        Expect(log.Observe(Row(305,6,6))==null, "new header required");
    }
    public static string Run() {
        count = 0;
        Loads();
        Listener();
        return count + " synthetic reader checks passed.";
    }
}
