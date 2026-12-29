// SPDX-FileCopyrightText: 2026 Better Radio contributors
// SPDX-License-Identifier: AGPL-3.0-only

using System;
using System.Collections.Generic;
using System.Globalization;

// Optional history only. Feed raw, complete lines from a single, previously
// scoped listener log. This object never returns a GameReceipt45.Snapshot.
internal sealed class ListenerEvidence45 {
    internal sealed class Sample {
        internal readonly long UnixMs,IconServed,Abi,Code,Mark;
        internal readonly bool? LocalSelection;
        internal readonly bool RouteConflict;
        internal readonly long? WriteDelta,SignalDelta;
        internal Sample(long utc,long icons,bool? local,bool conflict,long? writes,long? signal,long abi,long code,long mark){
            Abi=abi;Code=code;Mark=mark;
            UnixMs=utc;IconServed=icons;LocalSelection=local;RouteConflict=conflict;
            WriteDelta=writes;SignalDelta=signal;
        }
    }
    const string Begin="listener station-18 begin ";
    long start,utc,at,world,slot,writes,signal;
    bool local;
    static bool Numeric(string value,out long n){
        n=0;
        return value!=null&&value.Length>0&&value.Length<=19&&
            Int64.TryParse(value,NumberStyles.None,CultureInfo.InvariantCulture,out n)&&n>=0;
    }
    static bool Read(Dictionary<string,string> map,string field,out long n){
        string text;
        n=0;
        return map.TryGetValue(field,out text)&&Numeric(text,out n);
    }
    internal void Reset(){start=0;local=false;utc=at=0;}
    // Reset on a new stream, a rotation, truncation, a partial line or a gap.
    internal Sample Observe(string line){
        if(String.IsNullOrEmpty(line)||line.Length>4096){Reset();return null;}
        foreach(char c in line)if(c<32||c>126){Reset();return null;}
        if(line.StartsWith("listener ",StringComparison.Ordinal)){
            Reset();
            if(line.StartsWith(Begin,StringComparison.Ordinal))
                Numeric(line.Substring(Begin.Length),out start);
            return null;
        }
        if(start==0||!line.StartsWith("station11 ",StringComparison.Ordinal))return null;
        if(line.StartsWith("station11 abi=",StringComparison.Ordinal)&&at==0)return null;
        if(line.StartsWith("station11 connected at=",StringComparison.Ordinal)){local=false;return null;}
        if(!line.StartsWith("station11 utc=",StringComparison.Ordinal)){Reset();return null;}
        bool previous=local;
        local=false;
        string[] fields=line.Substring(10).Split(' ');
        var map=new Dictionary<string,string>(StringComparer.Ordinal);
        foreach(string item in fields){
            int i=item.IndexOf('=');
            if(i<=0||i==item.Length-1||item.LastIndexOf('=')!=i)return null;
            string name=item.Substring(0,i);
            if(map.ContainsKey(name))return null;
            map.Add(name,item.Substring(i+1));
        }
        long t,k,f,abi,code,w,size,s,r,v,icons,elapsed;
        string worlds,state;
        if(!Read(map,"utc",out t)||t==0||t>253402300799999L||!Read(map,"at",out k)
            ||k<start||!Read(map,"flags",out f)||f>16383||!Read(map,"abi",out abi)
            ||!Read(map,"code",out code)||!Read(map,"slot",out s)
            ||!Read(map,"write",out r)||!Read(map,"signal",out v)
            ||!Read(map,"served",out icons)||!Read(map,"max_us",out elapsed)
            ||!map.TryGetValue("worlds",out worlds)||!map.TryGetValue("state",out state))
            return null;
        var pair=worlds.Split('/');
        if(pair.Length!=2||!Numeric(pair[0],out w)||!Numeric(pair[1],out size))return null;
        if(t<=utc||k<=at){Reset();return null;}
        // Identical selection mask to run33 Poll::selected, with the validity
        // preconditions in Poll::read. Ignore icon delivery and player status.
        bool conflict=(f&256)!=0;
        long route=f&(2|4|8|16|2048);
        bool selected=state=="Local"&&route==2&&!conflict&&(f&4097)==4097&&
            (abi&11)==11&&code==1&&s<=24&&w!=0;
        bool? observed=selected?(bool?)true:
            state=="Closed"&&route==8&&!conflict?(bool?)false:null;
        bool comparable=selected&&previous&&world==w&&slot==s&&t-utc<=7000&&
            k-at<=7000&&r>=writes&&v>=signal;
        long mark;
        if(!Read(map,"mark",out mark))mark=-1;
        var sample=new Sample(t,icons,observed,conflict,
            comparable?(long?)(r-writes):null,comparable?(long?)(v-signal):null,abi,code,mark);
        utc=t;at=k;local=selected;world=w;slot=s;writes=r;signal=v;
        return sample;
    }
}
