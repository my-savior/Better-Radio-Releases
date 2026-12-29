#include "owner.h"
#include <string.h>
/* Strictly a local test endpoint with an externally ordered commit point.
   No lock, spin, timer, global registration or request for private keys. */
#define D2_WINDOW UINT64_C(145)
_Static_assert(sizeof(d2_binding)==32u, "binding layout");
_Static_assert(sizeof(d2_line)==392u, "line layout");
_Static_assert(sizeof(d2_text)==1192u, "text layout");
_Static_assert(sizeof(d2_art)==262168u, "art layout");

static int valid_binding(const d2_binding *b) {
    return b && b->size>=sizeof(*b) && b->version==D2_VERSION &&
           b->lifetime && b->view && b->station;
}
static int match(const d2_owner *s,const d2_binding *b) {
    return s && s->alive && valid_binding(b) && b->lifetime==s->bound.lifetime &&
           b->view==s->bound.view && b->station==s->bound.station;
}
static int valid_line(const d2_line *l) {
    uint32_t i=0;
    if(l->size!=sizeof(*l) || !l->length || l->length>D2_LINE) return 0;
    while(i<l->length) {
        uint32_t cp=l->value[i++], n=0, floor=0;
        if(cp<0x80u) { if(cp<32u || cp==127u) return 0; continue; }
        if(cp>=0xc2u && cp<=0xdfu) { n=1; floor=128; cp&=31u; }
        else if(cp>=0xe0u && cp<=0xefu) { n=2; floor=2048; cp&=15u; }
        else if(cp>=0xf0u && cp<=0xf4u) { n=3; floor=65536; cp&=7u; }
        else return 0;
        if(n>l->length-i) return 0;
        while(n>0u) {
            const uint32_t v=l->value[i++];
            if((v&192u)!=128u) return 0;
            cp=(cp<<6u)|(v&63u);
            --n;
        }
        if(cp<floor || cp<=159u || cp>0x10ffffu ||
           (cp>=0xd800u && cp<=0xdfffu)) return 0;
    }
    return 1;
}
static int same_line(const d2_line *a, const d2_line *b) {
    return a->length==b->length && memcmp(a->value,b->value,a->length)==0;
}
static void copy_line(d2_line *d,const d2_line *s) {
    d->size=(uint32_t)sizeof(*d);
    d->length=s->length;
    memcpy(d->value,s->value,s->length);
}

int32_t d2_open(d2_owner *s,const d2_binding *b,const uint8_t *plane,uint32_t bytes) {
    if(!s || !valid_binding(b) || !plane || bytes!=D2_BYTES) return D2_INVALID;
    if(s->alive || b->lifetime<=s->bound.lifetime) return D2_WITHDRAWN;
    memset(s,0,sizeof(*s));
    s->bound=*b;
    s->private_art=plane;
    s->alive=1;
    return D2_OK;
}
void d2_close(d2_owner *s) {
    if(!s) return;
    s->private_art=NULL;
    s->alive=0;
    s->ready=0;
    s->sealed=0;
    memset(&s->now,0,sizeof(s->now));
}
int32_t d2_cut(d2_owner *s,const d2_binding *b,uint64_t revision) {
    if(!match(s,b) || !revision || revision<=s->revision) return D2_WITHDRAWN;
    s->revision=revision;
    s->ready=0;
    s->sealed=0;
    memset(&s->now,0,sizeof(s->now));
    return D2_OK;
}
int32_t d2_offer(d2_owner *s,const d2_binding *b,const d2_text *p,uint64_t observation,
                 uint64_t delivered_ms,uint64_t original_age_ms) {
    if(!match(s,b)) return D2_WITHDRAWN;
    if(!p || p->size<sizeof(*p) || p->version!=D2_VERSION) return D2_UNSUPPORTED;
    if(!s->revision || p->revision!=s->revision || observation<=s->observation)
        return D2_WITHDRAWN;
    if(!valid_line(&p->station_name) || !valid_line(&p->title) || !valid_line(&p->artist))
        return D2_INVALID;
    if(s->sealed && (!same_line(&p->title,&s->now.title) ||
       !same_line(&p->artist,&s->now.artist) ||
       !same_line(&p->station_name,&s->now.station_name))) return D2_INVALID;
    if(delivered_ms<s->last_time) { d2_close(s); return D2_WITHDRAWN; }
    if(original_age_ms>=D2_WINDOW) return D2_PENDING;
    s->now.size=(uint32_t)sizeof(s->now);
    s->now.version=D2_VERSION;
    s->now.revision=p->revision;
    copy_line(&s->now.station_name,&p->station_name);
    copy_line(&s->now.title,&p->title);
    copy_line(&s->now.artist,&p->artist);
    s->delivered=delivered_ms;
    s->last_time=delivered_ms;
    s->age=original_age_ms;
    s->observation=observation;
    s->sealed=1;
    s->ready=1;
    return D2_OK;
}
int32_t d2_read_art(const d2_owner *s,const d2_binding *b,d2_art *out) {
    if(!match(s,b)) return D2_WITHDRAWN;
    if(!out || out->size<sizeof(*out) || out->version!=D2_VERSION) return D2_UNSUPPORTED;
    out->size=(uint32_t)sizeof(*out);
    out->width=D2_EDGE;
    out->height=D2_EDGE;
    out->stride=D2_EDGE*4;
    out->length=D2_BYTES;
    memcpy(out->rgba,s->private_art,D2_BYTES);
    return D2_OK;
}
int32_t d2_read_text(d2_owner *s,const d2_binding *b,uint64_t local_ms,d2_text *out) {
    if(!match(s,b)) return D2_WITHDRAWN;
    if(!out || out->size<sizeof(*out) || out->version!=D2_VERSION) return D2_UNSUPPORTED;
    if(local_ms<s->last_time) { d2_close(s); return D2_WITHDRAWN; }
    s->last_time=local_ms;
    if(!s->ready || local_ms-s->delivered>=D2_WINDOW-s->age) {
        s->ready=0;
        return D2_PENDING;
    }
    *out=s->now;
    return D2_OK;
}
