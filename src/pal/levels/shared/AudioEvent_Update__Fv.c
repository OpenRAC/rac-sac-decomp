/* AudioEvent_Update__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the timed audio events by 1/25 second and ends those whose time is over. Stops
 * at an active event when it has already passed as many as the counter says there are.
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
extern AudioEvent D_L01_003B37B8[];

#define MAX_AUDIO_EVENTS 32

extern void AudioEvent_Delete__FP10AudioEvent(AudioEvent *event);

void AudioEvent_Update__Fv(void)
{
    unsigned int i;
    unsigned int seen = 0;

    for (i = 0; i < MAX_AUDIO_EVENTS; i++) {
        AudioEvent *event = &D_L01_003B37B8[i];

        if (!event->active) {
            continue;
        }
        if (event->timed) {
            event->timeLeft -= 1.0f / 25.0f;
            if (event->timeLeft <= 0.0f) {
                AudioEvent_Delete__FP10AudioEvent(event);
                continue;
            }
        }
        if (seen++ >= D_L01_00279720.active) {
            break;
        }
    }
}
