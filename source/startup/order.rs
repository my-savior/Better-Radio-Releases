//! D2.3 order-only barrier inside the existing BR worker. Never an authorization.
//! The original install, title, binding, station and provider checks still own admission.
use std::time::{Duration,Instant};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Problem {
    Layout, BadParked, Conflicting, Deadline, Ownership, MissingApi, InvalidSnapshot, Failed, Changed, Rejected, Station,
}
impl Problem {
    pub fn name(self)->&'static str {
        match self {
            Self::Layout=>"layout", Self::BadParked=>"bad-off", Self::Conflicting=>"conflict",
            Self::Deadline=>"timeout", Self::Ownership=>"owner", Self::MissingApi=>"no-status-api",
            Self::InvalidSnapshot=>"invalid-status", Self::Failed=>"host-failed", Self::Changed=>"changed",
            Self::Rejected=>"binding-rejected", Self::Station=>"station-rejected",
        }
    }
}

#[repr(C)]
#[derive(Default)]
pub struct Core {
    pub size:u32, pub state:i32, pub loaded:u32, pub failed:u32, pub title:u64, pub tick:u64,
    pub luau:u32, pub reserved:u32,
}
// Only a copy of the public GameUI header, including context. No entry is called.
// No getter here reads player data, a phone event or the script-only status string.
#[repr(C)]
#[derive(Default)]
pub struct UiHeader {
    pub size:u32, pub version:u32, pub available:u32, pub reserved:u32, pub context:usize,
}
const _:()=assert!(size_of::<Core>()==40 && size_of::<UiHeader>()==24);
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Inactive { pub core:Option<Stamp>,pub off:Option<Stamp> }
pub type Stamp=(u64,u64,u64); // bytes, birth and last write. Evidence, never authority.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Seen {
    Plain, Inactive(Inactive), Candidate, Waiting(usize),
    Published { owner:usize, context:usize, tick:Option<u64> },
}
pub type Result<T>=std::result::Result<T,Problem>;

fn status(read:&mut impl FnMut(&mut Core)->i32,title:usize)->Result<Option<Option<u64>>>{
    let mut s=Core{size:size_of::<Core>() as u32,..Core::default()};
    if read(&mut s)!=1 || !matches!(s.size,24|40) {
        return Err(Problem::InvalidSnapshot)
    }
    match s.state {
        0|1=>Ok(None),
        2 if s.title==title as u64 && title!=0=>Ok(Some((s.size>=32).then_some(s.tick))),
        2=>Err(Problem::Ownership),
        3=>Err(Problem::Failed),
        _=>Err(Problem::InvalidSnapshot),
    }
}
// One sample: verify the same host on both sides of the table copy.
// ACTIVE records the *order* of initialisation. It does not prove healthy apps.
pub fn snapshot(owner:usize,title:usize,mut read:impl FnMut(&mut Core)->i32,
                ui:impl FnOnce(&mut UiHeader)->i32)->Result<Seen>{
    if owner==0 || title==0{return Err(Problem::Ownership)}
    let Some(first)=status(&mut read,title)? else{return Ok(Seen::Waiting(owner))};
    let mut header=UiHeader{size:size_of::<UiHeader>() as u32,..UiHeader::default()};
    match ui(&mut header) {
        0=>return Ok(Seen::Waiting(owner)),
        1 if header.size==size_of::<UiHeader>() as u32 && header.version==1 &&
            header.context!=0 && header.available<=1=>{},
        _=>return Err(Problem::InvalidSnapshot),
    }
    let last=status(&mut read,title)?.ok_or(Problem::Changed)?;
    if last<first || first.is_some()!=last.is_some(){return Err(Problem::Changed)}
    if header.available==0{return Ok(Seen::Waiting(owner))}
    Ok(Seen::Published{owner,context:header.context,tick:last})
}

pub trait Source {
    fn observe(&mut self)->Result<Seen>;
}
pub trait Clock {
    fn remaining(&self)->Duration;
    fn yield_worker(&mut self,remaining:Duration);
}
pub struct Limit(pub Instant);
impl Clock for Limit {
    fn remaining(&self)->Duration{self.0.saturating_duration_since(Instant::now())}
    fn yield_worker(&mut self,left:Duration){std::thread::sleep(left.min(Duration::from_millis(25)))}
}
#[derive(Debug,Clone,Copy,PartialEq,Eq)]
pub enum Path { Untouched, NoLocalCandidate, Disabled, NoEntry, AfterVise }
impl Path {
    pub fn name(self)->&'static str{
        match self {Self::Untouched=>"other", Self::NoLocalCandidate=>"original",Self::Disabled=>"vise-off",
            Self::NoEntry=>"no-entry", Self::AfterVise=>"after-vise"}
    }
}
fn fresh<S:Source,C:Clock>(s:&mut S,clock:&C)->Result<Seen>{
    if clock.remaining().is_zero(){return Err(Problem::Deadline)}
    let sample=s.observe()?;
    if clock.remaining().is_zero(){return Err(Problem::Deadline)}
    Ok(sample)
}
fn stable(prior:Seen,now:Seen)->bool{
    match (prior,now){
        (Seen::Plain,Seen::Plain)=>true,
        (Seen::Inactive(a),Seen::Inactive(b))=>a==b && (a.core.is_some() || a.off.is_some()),
        (Seen::Published{owner:a,context:b,tick:t},Seen::Published{owner:c,context:d,tick:u})=>
            a==c && b==d && t.is_some()==u.is_some() && t<=u,
        _=>false,
    }
}
// Scope is only a narrowing filter after the original host and installation checks.
// Match actual host names using BR's Windows path comparison, never a dir label.
pub fn target(id:&str,engine:u8,mut named:impl FnMut(&str)->bool)->bool {
    engine==0 && id=="r02-trial-vodka" &&
        (named("vodka-continued.exe") || named("vodka.exe"))
}

// A newly visible host invalidates both checks, including a transition during
// station verification. Never retry a failed check, never start a second worker.
pub fn admit<S:Source,C:Clock,T>(source:Option<S>,clock:&mut C,
        mut confirm:impl FnMut()->bool,mut station:impl FnMut()->Option<T>)->Result<(Path,T)>{
    let Some(mut source)=source else {
        if !confirm(){return Err(Problem::Rejected)}
        if clock.remaining().is_zero(){return Err(Problem::Deadline)}
        return station().map(|v|(Path::Untouched,v)).ok_or(Problem::Station)
    };
    let mut appeared=false;
    let mut bound=None;
    let mut published=None;
    loop {
        let sample=fresh(&mut source,clock)?;
        if published.is_some_and(|p|!stable(p,sample)){return Err(Problem::Changed)}
        match sample {
            Seen::Plain|Seen::Inactive(_) if appeared=>return Err(Problem::Changed),
            Seen::Plain|Seen::Inactive(_)|Seen::Published{..}=>{
                if let Seen::Published{owner,context,..}=sample {
                    if owner==0 || context==0 || bound.is_some_and(|b|b!=owner){return Err(Problem::Changed)}
                }
                if !confirm(){return Err(Problem::Rejected)}
                let mut post=fresh(&mut source,clock)?;
                if stable(sample,post) {
                    let accepted=station().ok_or(Problem::Station)?;
                    let last=fresh(&mut source,clock)?;
                    if stable(post,last){
                        return Ok((match last {
                            Seen::Plain=>Path::NoLocalCandidate,
                            Seen::Inactive(p) if p.off.is_some()=>Path::Disabled,
                            Seen::Inactive(_)=>Path::NoEntry,
                            Seen::Published{..}=>Path::AfterVise,
                            _=>return Err(Problem::Changed),
                        },accepted))
                    }
                    post=last;
                }
                // Only the change from no local candidate to a visible provider
                // permits a second pass. Before that pass no station was started.
                if !matches!(sample,Seen::Plain|Seen::Inactive(_)) || appeared{return Err(Problem::Changed)}
                appeared=true;
                match post {
                    Seen::Waiting(id)|Seen::Published{owner:id,..} if id!=0=>bound=Some(id),
                    Seen::Candidate=>{},
                    _=>return Err(Problem::Changed),
                }
                if matches!(post,Seen::Published{..}){
                    published=Some(post);
                    continue;
                }
            }
            Seen::Waiting(id)=>{
                if id==0 || bound.is_some_and(|b|b!=id){return Err(Problem::Changed)}
                bound=Some(id);appeared=true;
            }
            Seen::Candidate=>{
                if bound.is_some(){return Err(Problem::Changed)}
                appeared=true;
            }
        }
        let remaining=clock.remaining();
        if remaining.is_zero(){return Err(Problem::Deadline)}
        clock.yield_worker(remaining);
    }
}

// Keep the same reader (and the existing temporary module reference) up to
// publication. Recheck after writing the preparation log, before LIVE.set.
// A changed fourth observation cancels this start without a second worker.
pub struct Final<S>(S,Option<Seen>);
impl<S:Source> Final<S>{
    pub fn new(s:S)->Self { Self(s,None) }
    pub fn check(&mut self,c:&impl Clock)->Result<()> {
        let before=self.1.ok_or(Problem::Changed)?;
        let after=fresh(&mut self.0,c)?;
        if stable(before,after){Ok(())}else{Err(Problem::Changed)}
    }
}
impl<S:Source> Source for &mut Final<S>{
    fn observe(&mut self)->Result<Seen> {
        let v=self.0.observe()?;
        self.1=Some(v);
        Ok(v)
    }
}
