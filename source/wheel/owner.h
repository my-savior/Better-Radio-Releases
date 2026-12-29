#ifndef D2_LOCAL_OWNER_H
#define D2_LOCAL_OWNER_H
/* First-party fixture only. Never exposes this state to a real plugin. */
#include "row.h"
#ifdef __cplusplus
extern "C" {
#endif
struct d2_owner {
    d2_binding bound;
    const uint8_t *private_art;
    d2_text now;
    uint64_t revision, delivered, last_time, observation, age;
    uint32_t alive, ready, sealed;
};
/* Caller must revoke the previous owner BEFORE rebinding and use a new
   lifetime/view. The BR-owned input plane is immutable for this lifetime. */
int32_t d2_open(d2_owner *s, const d2_binding *b, const uint8_t *plane, uint32_t bytes);
void d2_close(d2_owner *s);
int32_t d2_cut(d2_owner *s, const d2_binding *b, uint64_t revision);
int32_t d2_offer(d2_owner *s, const d2_binding *b, const d2_text *p, uint64_t observation,
                 uint64_t delivered_ms, uint64_t original_age_ms);
#ifdef __cplusplus
}
#endif
#endif
