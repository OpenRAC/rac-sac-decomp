/* AudioEvent_Delete__FP10AudioEvent -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends an audio event if it is active, and counts it out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct AudioEvent {
    float loudness;                 /* 0x00 */
    float nearDistSq;               /* 0x04 */
    float farDistSq;                /* 0x08 */
    float timeLeft;                 /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    unsigned short flags;           /* 0x1C */
    unsigned char active;           /* 0x1E */
    unsigned char timed;            /* 0x1F */
} AudioEvent;

typedef struct AudioEventStats {
    int active;                     /* 0x00 */
} AudioEventStats;

extern AudioEventStats D_L01_00279720;

void AudioEvent_Delete__FP10AudioEvent(AudioEvent *event)
{
    if (event->active) {
        event->active = 0;
        D_L01_00279720.active--;
    }
}
