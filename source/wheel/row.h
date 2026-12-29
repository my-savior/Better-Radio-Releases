#ifndef D2_PRIVATE_ROW_H
#define D2_PRIVATE_ROW_H
/* Offline discussion specimen. No VISE declarations, exported symbols, DLL,
   registration, addresses, IPC layout, control, credentials or audio.
   A trusted in-process test host owns all storage. All operations and the
   actual use of a row must be serialized by the SAME final owner. */
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define D2_OK           INT32_C(0)
#define D2_UNSUPPORTED  INT32_C(1)
#define D2_WITHDRAWN    INT32_C(2)
#define D2_PENDING      INT32_C(3)
#define D2_INVALID      INT32_C(4)
#define D2_VERSION      UINT32_C(1)
#define D2_LINE         384
#define D2_EDGE         256
#define D2_BYTES        (D2_EDGE * D2_EDGE * 4)

typedef struct d2_binding {
    uint32_t size;
    uint32_t version;
    uint64_t lifetime; /* never recycle after a host or route change */
    uint64_t station;
    uint64_t view;     /* fresh on reopen or device reset */
} d2_binding;

typedef struct d2_line {
    uint32_t size;
    uint32_t length;   /* UTF-8 bytes, no terminator required */
    uint8_t value[D2_LINE];
} d2_line;

typedef struct d2_text {
    uint32_t size;
    uint32_t version;
    uint64_t revision;
    d2_line station_name;
    d2_line title;
    d2_line artist;
} d2_text;

typedef struct d2_art {
    uint32_t size;
    uint32_t version;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    uint32_t length;
    uint8_t rgba[D2_BYTES]; /* top down RGBA8, copied into receiver storage */
} d2_art;

typedef struct d2_owner d2_owner;
/* Caller supplies writable independent storage and its size/version.
   Only D2_OK gives usable values. One final synchronous read per adoption.
   No transport of rows to another queue. Times are on one local clock.
   A retained result conveys no permission to draw a later frame. */
int32_t d2_read_art(const d2_owner *owner, const d2_binding *binding, d2_art *out);
int32_t d2_read_text(d2_owner *owner, const d2_binding *binding,
                     uint64_t local_ms, d2_text *out);
#ifdef __cplusplus
}
#endif
#endif
