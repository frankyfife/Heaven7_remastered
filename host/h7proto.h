/*
 * Shared-memory protocol between the player (64 bit) and the engine workers
 * (32 bit, h7host.dll).  Only fixed-size fields, no pointers.
 */
#ifndef H7PROTO_H
#define H7PROTO_H

#include <stdint.h>

#define H7_MAGIC          0x37483753u   /* "S7H7" */
#define H7_PROTO_VERSION  2u
#define H7_MAX_SLOTS      4u
#define H7_JOB_RING       8u
#define H7_TIMELINE_CAP   65536u
#define H7_PIXEL_OFFSET   4096u         /* pixel slots start here in a worker mapping */
#define H7_TICKS_PER_SEC  1193180.0     /* the engine's native time base (PIT ticks) */

#define H7_FRAME_DENSE    1u            /* every worker must step this frame (stateful scene) */

typedef struct H7Job {
    uint32_t frame;                     /* index into the timeline */
    uint32_t slot;                      /* pixel slot to render into */
} H7Job;

typedef struct H7Done {
    uint32_t frame;
    uint32_t slot;
    float    render_ms;                 /* time for the full frame */
    float    step_ms;                   /* time spent stepping skipped frames before it */
    uint32_t stepped;                   /* number of frames stepped without rendering */
    uint32_t presented;                 /* 0 if the engine produced no picture */
} H7Done;

typedef struct H7WorkerShm {
    uint32_t magic, version;
    uint32_t width, height;             /* render size in pixels */
    uint32_t slots;                     /* number of pixel slots */
    uint32_t slot_bytes;                /* size of one slot */
    volatile int32_t  ready;            /* worker: precalc finished, waiting for jobs */
    volatile int32_t  quit;             /* player: please exit */
    volatile int32_t  ended;            /* worker: engine has left its main loop */
    volatile uint32_t job_head;         /* player: jobs posted */
    volatile uint32_t job_tail;         /* worker: jobs finished */
    volatile uint32_t done_head;        /* worker: results written */
    H7Job    jobs[H7_JOB_RING];
    H7Done   done[H7_JOB_RING];
    uint32_t pid;
} H7WorkerShm;

typedef struct H7Timeline {
    uint32_t magic, version;
    volatile uint32_t head;             /* number of frames published so far */
    uint32_t reserved;
    uint32_t ticks[H7_TIMELINE_CAP];    /* demo time of each frame in engine ticks */
    uint8_t  flags[H7_TIMELINE_CAP];
} H7Timeline;

#endif
