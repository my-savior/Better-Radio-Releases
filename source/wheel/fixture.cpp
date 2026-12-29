// Cross-language offline test. No injection, DLL, native or host access.
// These are observations in a closed test, not a loader or identity check.
#include "owner.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <string_view>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#define REQUIRE(x) do { if(!(x)) { std::fprintf(stderr,"fail %d %s\n",__LINE__,#x); std::exit(5); } } while(false)
using U=std::uint32_t;
using Id=std::uint64_t;
using Bytes=std::array<uint8_t,D2_BYTES>;
static_assert(sizeof(d2_binding)==32 && sizeof(d2_text)==1192 && sizeof(d2_art)==262168);
static_assert(offsetof(d2_text,artist)==800 && offsetof(d2_art,rgba)==24);
static d2_binding bind_row(Id life=1){return {sizeof(d2_binding),1,life,17,life+9};}
static d2_line line(std::string_view x){
    REQUIRE(x.size()<=D2_LINE);
    d2_line v{};
    v.size=sizeof(v);v.length=static_cast<U>(x.size());
    std::memcpy(v.value,x.data(),x.size());
    return v;
}
static d2_text page(Id n){
    return {sizeof(d2_text),1,n,line("Better Radio"),line(n==2?"浪潮":"海岸"),line(n==2?"乙":"甲")};
}
static d2_text sink(){
    d2_text t{};t.size=sizeof(t);t.version=1;return t;
}
static bool equal(const d2_text& a,const d2_text& b){return std::memcmp(&a,&b,sizeof(a))==0;}
static void icon(d2_owner& s,const d2_binding& b,const Bytes& bytes){
    auto img=std::make_unique<d2_art>();
    img->version=1;img->size=sizeof(*img)-1;
    REQUIRE(d2_read_art(&s,&b,img.get())==D2_UNSUPPORTED);
    img->size=sizeof(*img);
    REQUIRE(d2_read_art(&s,&b,img.get())==D2_OK);
    REQUIRE(img->width==256 && img->height==256 && img->stride==1024 && img->length==bytes.size());
    REQUIRE(!std::memcmp(img->rgba,bytes.data(),bytes.size()));
    img->rgba[0]^=1u;
    REQUIRE(img->rgba[0]!=bytes[0]);
}
static void edges(const Bytes& plane) {
    d2_owner s{}; auto b=bind_row();auto old=b;
    REQUIRE(d2_open(&s,&b,plane.data(),D2_BYTES-1)==D2_INVALID);
    REQUIRE(d2_open(&s,&b,plane.data(),D2_BYTES)==D2_OK);
    icon(s,b,plane);
    auto out=sink();auto a=page(1);
    REQUIRE(d2_read_text(&s,&b,10,&out)==D2_PENDING);
    REQUIRE(d2_cut(&s,&b,1)==D2_OK);
    REQUIRE(d2_offer(&s,&b,&a,1,10,145)==D2_PENDING);
    REQUIRE(d2_offer(&s,&b,&a,1,10,1)==D2_OK);
    a.artist=line("丙");
    REQUIRE(d2_offer(&s,&b,&a,2,11,0)==D2_INVALID);
    REQUIRE(d2_read_text(&s,&b,153,&out)==D2_OK && equal(out,page(1)));
    REQUIRE(d2_read_text(&s,&b,154,&out)==D2_PENDING);
    a=page(1);
    REQUIRE(d2_offer(&s,&b,&a,1,154,0)==D2_WITHDRAWN);
    REQUIRE(d2_offer(&s,&b,&a,2,154,0)==D2_OK);
    for(U i=0;i<sizeof(d2_text);++i){
        auto target=out;target.size=i;
        auto original=target;
        REQUIRE(d2_read_text(&s,&b,154,&target)==D2_UNSUPPORTED && equal(target,original));
    }
    auto wrong=out;wrong.version=2;
    REQUIRE(d2_read_text(&s,&b,154,&wrong)==D2_UNSUPPORTED);
    for(U i=0;i<5;++i){
        auto other=b;
        if(i==0) ++other.version;
        if(i==1) --other.size;
        if(i==2) ++other.station;
        if(i==3) ++other.view;
        if(i==4) ++other.lifetime;
        REQUIRE(d2_read_text(&s,&other,154,&out)==D2_WITHDRAWN);
        REQUIRE(d2_cut(&s,&other,2)==D2_WITHDRAWN);
    }
    REQUIRE(d2_cut(&s,&b,3)==D2_OK);
    REQUIRE(d2_cut(&s,&b,2)==D2_WITHDRAWN);
    REQUIRE(d2_offer(&s,&b,&a,3,155,0)==D2_WITHDRAWN);
    REQUIRE(d2_read_text(&s,&b,155,&out)==D2_PENDING);
    REQUIRE(equal(out,page(1))); // old caller copy still intact, no permission to use
    d2_close(&s);
    REQUIRE(d2_open(&s,&old,plane.data(),D2_BYTES)==D2_WITHDRAWN);
    b=bind_row(2);
    REQUIRE(d2_open(&s,&b,plane.data(),D2_BYTES)==D2_OK);
    icon(s,b,plane);
    REQUIRE(d2_cut(&s,&b,1)==D2_OK);
    REQUIRE(d2_offer(&s,&old,&a,1,1,0)==D2_WITHDRAWN);
    REQUIRE(d2_read_text(&s,&old,1,&out)==D2_WITHDRAWN);
    for(const auto v:{"","\x01","\x7f","\xc0\xaf","\xe4\xb8","\xed\xa0\x80",
                      "\xf4\x90\x80\x80","\x80","\xe0\x80\x80","\xc2\x80"}){
        a.artist=line(v);
        REQUIRE(d2_offer(&s,&b,&a,1,1,0)==D2_INVALID);
    }
    a.artist=line(std::string_view("a\0b",3));REQUIRE(d2_offer(&s,&b,&a,1,1,0)==D2_INVALID);
    a.artist.length=D2_LINE+1;REQUIRE(d2_offer(&s,&b,&a,1,1,0)==D2_INVALID);
    std::string prefix;
    for(U i=0;i<126;++i)prefix+="歌";
    std::string second;
    for(U i=0;i<96;++i)second+="\xf0\x9f\x8e\xa4";
    const auto previous=out;
    for(U i=2;i<=8194;++i){
        a=page(i);a.title=line(prefix+std::to_string(100000u+i));a.artist=line(second);
        REQUIRE(a.title.length==384 && a.artist.length==384);
        REQUIRE(d2_cut(&s,&b,i)==D2_OK && d2_offer(&s,&b,&a,i,i,0)==D2_OK);
        REQUIRE(d2_read_text(&s,&b,i,&out)==D2_OK && equal(out,a));
    }
    REQUIRE(equal(previous,page(1)));
    REQUIRE(d2_read_text(&s,&b,3,&out)==D2_WITHDRAWN);
    REQUIRE(d2_read_text(&s,&b,8194,&out)==D2_WITHDRAWN);
    d2_close(&s);
    std::puts("boundary short_buffers=1192 invalid_lines=12 pairs384=8193 old_copy=1 reopen=1 expiry=1 backwards=1");
}

// A separate capability witness, never obtained by parsing a release number.
// Legacy (stock) has no documented row attachment; private is a hypothetical
// host contract. This deliberately makes no statement that a plugin can load.
struct Info {
    U sdk,callbacks,owner_bits,station_bits;
    bool paired,active,can_revoke;
};
static bool eligible(const Info& v){
    bool known=(v.sdk==110 && v.callbacks==96)||(v.sdk==120 && v.callbacks==112);
    return known && v.paired && v.active && v.can_revoke && v.owner_bits==15 && v.station_bits==15;
}
static void controls(const Bytes& bytes){
    U accepted=0,refused=0,first_ok=0;
    for(U tag:{110u,120u}){
        const U count=tag==110?96u:112u;
        for(bool br_first:{false,true}){
            // BR and VISE are observations. Neither claims a shared resource.
            Info v{tag,count,0,0,false,false,false};
            const auto br=[&](){v.active=true;};
            const auto vise=[&](){v.owner_bits=15;v.paired=true;};
            if(br_first)br();else vise();
            REQUIRE(!eligible(v));
            if(br_first)vise();else br();
            REQUIRE(!eligible(v)); // real published table only
            Info wrong=v;wrong.callbacks=tag==110?112u:96u;
            wrong.can_revoke=true;wrong.station_bits=15;
            REQUIRE(!eligible(wrong));
            for(U mask=0;mask<2048;++mask) {
                auto c=v;
                c.owner_bits=mask&15u;c.station_bits=(mask>>4u)&15u;
                c.can_revoke=(mask&256u)!=0;c.active=(mask&512u)!=0;c.paired=(mask&1024u)!=0;
                REQUIRE(eligible(c)==(mask==2047u));
                if(eligible(c))++accepted;else ++refused;
            }
            // Keep the published interface and the test-only recipient apart.
            v.can_revoke=true;v.station_bits=15;
            REQUIRE(eligible(v));
            for(U count_used=0;count_used<=64;++count_used){
                // A foreign table is kept entirely out of the C API.
                std::array<U,64> control{},observed{};
                for(U i=0;i<count_used;++i)control[i]=100u+i;
                observed=control;
                auto app=[](auto& bank){
                    auto it=std::find(bank.begin(),bank.end(),0u);
                    if(it==bank.end())return false;
                    *it=777;return true;
                };
                const bool baseline=app(control);
                d2_owner s{};const auto b=bind_row();
                if(!br_first)REQUIRE(app(observed)==baseline);
                REQUIRE(d2_open(&s,&b,bytes.data(),D2_BYTES)==D2_OK);
                icon(s,b,bytes);
                auto t=page(1),out=sink();
                REQUIRE(d2_cut(&s,&b,1)==D2_OK && d2_offer(&s,&b,&t,1,0,0)==D2_OK);
                REQUIRE(d2_read_text(&s,&b,0,&out)==D2_OK && equal(t,out));
                d2_close(&s);
                if(br_first)REQUIRE(app(observed)==baseline);
                REQUIRE(control==observed && baseline==(count_used<64));
                ++first_ok;
            }
        }
    }
    REQUIRE(accepted==4 && refused==8188 && first_ok==260);
    std::puts("contracts stock_attachment=0 hypothetical=4 missing_refused=8188 phone_capacity_equal=260");
}

// 0,1 order the two cuts. 2,3 deliver future/late replies. 4,5 simulate
// separate early field reads. 6 is the only irreversible synchronous use.
// An independently scheduled eligible draw is available after the sequence.
static void orders(const Bytes& bytes,bool inline_pair) {
    U runs=0,after=0,now=0,later=0,rejected=0;
    std::array<int,7> events{0,1,2,3,4,5,6};
    do {
        std::array<U,7> pos{};
        for(U i=0;i<7;++i)pos[static_cast<U>(events[i])]=i;
        if(pos[0]>pos[1] || pos[4]>pos[6] || pos[5]>pos[6])continue;
        ++runs;
        d2_owner s{};auto b=bind_row(runs);
        REQUIRE(d2_open(&s,&b,bytes.data(),D2_BYTES)==D2_OK);
        Id current=1,shown=1,obs=1;auto initial=page(1);
        REQUIRE(d2_cut(&s,&b,1)==D2_OK && d2_offer(&s,&b,&initial,obs,0,0)==D2_OK);
        std::array<bool,4> held{};
        auto offer=[&](Id n,U t){
            auto v=page(n);
            const auto result=d2_offer(&s,&b,&v,++obs,t,0);
            REQUIRE(result==(n==current?D2_OK:D2_WITHDRAWN));
        };
        auto use=[&](U t,bool expected_ready){
            auto out=sink();const auto result=d2_read_text(&s,&b,t,&out);
            if(!expected_ready){REQUIRE(result==D2_PENDING);return false;}
            REQUIRE(result==D2_OK && equal(out,page(current)));
            shown=out.revision;return true;
        };
        for(U t=0;t<7;++t){
            int e=events[t];
            if(e<2){
                current=static_cast<Id>(e)+2;
                REQUIRE(d2_cut(&s,&b,current)==D2_OK);
                shown=0;
                if(inline_pair || held[current])offer(current,t);
            }else if(e<4){
                auto n=static_cast<Id>(e);
                held[n]=true;
                if(n<=current)offer(n,t);
                else {offer(n,t);++rejected;} // early arrival never makes it current
            }else {
                const Id active=1u+static_cast<U>(pos[0]<t)+static_cast<U>(pos[1]<t);
                const bool ready=inline_pair || active==1 || pos[active]<t;
                REQUIRE(active==current);
                if(e==6){
                    if(active==3)++after;
                    if(use(t,ready) && active==3)++now;
                }else{
                    auto scratch=sink();
                    REQUIRE(d2_read_text(&s,&b,t,&scratch)==(ready?D2_OK:D2_PENDING));
                    if(ready)REQUIRE(equal(scratch,page(current)));
                }
            }
            REQUIRE(!shown || shown==current);
        }
        if(shown!=3){++later;REQUIRE(use(8,true));}
        REQUIRE(shown==3);
        offer(1,9);offer(2,10);
        REQUIRE(use(11,true) && shown==3);
        d2_close(&s);
    }while(std::next_permutation(events.begin(),events.end()));
    REQUIRE(runs==840 && after==504 && now==(inline_pair?504u:420u) && later==840-now && rejected>0);
    std::printf("final inline=%u schedules=%u after_last=%u same_call=%u next_draw=%u last_correct=%u\n",
                static_cast<U>(inline_pair),runs,after,now,later,runs);
}

// A phone transition can happen between two frames. The host must retire the
// original binding even if the wheel appears open on both observations.
static void phone_focus(const Bytes& plane) {
    d2_owner s{};
    const auto before=bind_row(10), after=bind_row(11);
    auto first=page(1), last=page(2), out=sink();
    REQUIRE(d2_open(&s,&before,plane.data(),D2_BYTES)==D2_OK);
    REQUIRE(d2_cut(&s,&before,1)==D2_OK);
    REQUIRE(d2_offer(&s,&before,&first,1,100,0)==D2_OK);
    // Negative control. Silently skipping a frame alone leaves the old pair live.
    REQUIRE(d2_read_text(&s,&before,101,&out)==D2_OK && equal(out,first));
    d2_close(&s);
    REQUIRE(d2_read_text(&s,&before,102,&out)==D2_WITHDRAWN);
    REQUIRE(d2_open(&s,&before,plane.data(),D2_BYTES)==D2_WITHDRAWN);
    REQUIRE(d2_open(&s,&after,plane.data(),D2_BYTES)==D2_OK);
    REQUIRE(d2_offer(&s,&before,&first,2,103,0)==D2_WITHDRAWN);
    REQUIRE(d2_read_text(&s,&after,104,&out)==D2_PENDING);
    REQUIRE(d2_cut(&s,&after,2)==D2_OK);
    REQUIRE(d2_offer(&s,&after,&last,3,105,0)==D2_OK);
    REQUIRE(d2_read_text(&s,&after,106,&out)==D2_OK && equal(out,last));
    d2_close(&s);
    std::puts("phone_focus stale_without_retirement=1 stale_after_retirement=0");
}

int main(int argc,char**) {
    auto bytes=std::make_unique<Bytes>();
    if(argc==2) {
        for(U i=0;i<bytes->size();++i)(*bytes)[i]=static_cast<uint8_t>(i&255u);
    }else{
#ifdef _WIN32
        REQUIRE(_setmode(_fileno(stdin),_O_BINARY)!=-1);
#endif
        REQUIRE(std::fread(bytes->data(),1,bytes->size(),stdin)==bytes->size());
        REQUIRE(std::fgetc(stdin)==EOF);
    }
    edges(*bytes);controls(*bytes);phone_focus(*bytes);
    orders(*bytes,false);orders(*bytes,true);
    std::puts(argc==2?"PASS synthetic=1 live=0":"PASS private_plane=1 live=0 ipc=0 VISE=0 native=0");
    return 0;
}
