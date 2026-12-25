/* AudioEvent_Create__FffffPC4VEC3Uib -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an audio event in the first free record and returns it, or null when all the records
 * are in use. The two distances are stored squared.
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

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ AudioEvent *FindFree(void)
{
    AudioEvent *found = 0;
    unsigned int i;

    for (i = 0; i < MAX_AUDIO_EVENTS; i++) {
        if (!D_L01_003B37B8[i].active) {
            found = &D_L01_003B37B8[i];
            break;
        }
    }
    return found;
}

AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float loudness, float nearDist, float farDist, float duration, const VEC3 *pos, unsigned int flags, int timed)
{
    AudioEvent *event;

    if (D_L01_00279720.active >= MAX_AUDIO_EVENTS) {
        return 0;
    }
    event = FindFree();
    if (!event) {
        return 0;
    }
    event->loudness = loudness;
    event->timeLeft = duration;
    event->timed = timed;
    event->nearDistSq = nearDist * nearDist;
    event->farDistSq = farDist * farDist;
    event->flags = flags;
    Copy(&event->pos, pos);
    D_L01_00279720.active++;
    event->active = 1;
    return event;
}
