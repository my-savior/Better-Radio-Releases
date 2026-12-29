// SPDX-FileCopyrightText: 2026 Better Radio contributors
// SPDX-License-Identifier: AGPL-3.0-only

using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text.RegularExpressions;

// Consume complete lines from one selected Play interval only. No file is
// opened, no event path is returned and no plain Mod sentence is sufficient.
internal sealed class LoaderEvidence45 {
    // Only strip bounded SGR styling used by the loader. Reject other
    // controls and styling embedded in paths instead of repairing a path.
    static readonly Regex Style=new Regex(@"\x1b\[[0-9;]{0,16}m",RegexOptions.CultureInvariant,TimeSpan.FromMilliseconds(50));
    static readonly Regex Event=new Regex(
        @"\A(?:\[stderr\] )?(?<utc>[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}(?:\.[0-9]{1,7})?Z) +INFO +(?<host>larp|vodka)::mods: mod loaded mod_name=(?<name>[a-zA-Z0-9_.-]{1,64}) path=(?<path>[A-Za-z]:[\\/][^\x00-\x1f]{1,4096})\z",
        RegexOptions.CultureInvariant,TimeSpan.FromMilliseconds(50));
    static readonly string[] Formats={"yyyy-MM-dd'T'HH:mm:ss'Z'","yyyy-MM-dd'T'HH:mm:ss.FFFFFFF'Z'"};
    static readonly string[] Known={"vi_radio.asi","vi_radio.dll","vise_core.dll","vise_loader.dll",
        "vicehook.dll","fight_club.dll","menyoodx12.dll","carswap.dll","mousseinput.dll","worldsmith.asi",
        "gore_limit.asi","beautyluruntime.dll","ghst-trainer.dll","homestead.dll","wardrobestudio.asi",
        "extendedshops.asi","xinput1_4.dll","scripthookvi.dll","uikit.dll","wardrobestudioarchives.dll","mfgunlocker.dll","protagonist-swap.dll","betterradio-gameaudio.dll"};
    readonly HashSet<string> loaded=new HashSet<string>(StringComparer.Ordinal);
    readonly string host,runner,outer;
    readonly long start;
    bool ended;
    internal LoaderEvidence45(string verifiedHost,long startUnixMs,bool vodka){
        host=verifiedHost;runner=vodka?"vodka":"larp";start=startUnixMs;
        if(!vodka&&String.Equals(Path.GetFileName(host),"bin",StringComparison.OrdinalIgnoreCase))
            outer=Path.GetDirectoryName(host);
    }
    internal void End(){lock(loaded){ended=true;loaded.Clear();}}
    static bool Exact(string root,string path,string file){
        return root!=null&&String.Equals(Path.Combine(root,"mods",file),path,StringComparison.OrdinalIgnoreCase);
    }
    internal void Observe(string line,long now){
        if(String.IsNullOrEmpty(line)||line.Length>4608)return;
        if(line.StartsWith("[launcher] Play",StringComparison.Ordinal)){End();return;}
        if(now<start||start<=0||now>253402300799999L)return;
        Match m;
        try{
            if(line.IndexOf('\x1b')>=0){
                int drive=line.LastIndexOf(@":\",StringComparison.Ordinal);
                if(drive<0)drive=line.LastIndexOf(":/",StringComparison.Ordinal);
                if(drive<1||line.IndexOf('\x1b',drive-1)>=0)return;
                line=Style.Replace(line,"");
            }
            m=Event.Match(line);
        }catch(RegexMatchTimeoutException){return;}
        if(!m.Success||m.Groups["host"].Value!=runner)return;
        DateTimeOffset utc;
        if(!DateTimeOffset.TryParseExact(m.Groups["utc"].Value,Formats,CultureInfo.InvariantCulture,
            DateTimeStyles.AssumeUniversal|DateTimeStyles.AdjustToUniversal,out utc))return;
        long ms=utc.ToUnixTimeMilliseconds();
        if(ms<start||ms>now)return;
        string name=m.Groups["name"].Value.ToLowerInvariant();
        string path=m.Groups["path"].Value.Replace('/','\\');
        foreach(string file in Known){
            if(name!=Path.GetFileNameWithoutExtension(file))continue;
            if(!Exact(host,path,file)&&(file=="betterradio-gameaudio.dll"||!Exact(outer,path,file)))continue;
            lock(loaded){if(!ended)loaded.Add(file);}
            break;
        }
    }
    internal string Summary(out string[] names){
        lock(loaded){
            names=new string[0];
            if(ended||!loaded.Contains("betterradio-gameaudio.dll"))return "unknown";
            names=loaded.OrderBy(n=>n,StringComparer.Ordinal).ToArray();
            if(loaded.Contains("vi_radio.asi")||loaded.Contains("vi_radio.dll"))return "radio.co_loaded";
            if(loaded.Contains("vise_core.dll")||loaded.Contains("vise_loader.dll"))return "vise.co_loaded";
            return names.Length>1?"other.co_loaded":"unknown";
        }
    }
}
