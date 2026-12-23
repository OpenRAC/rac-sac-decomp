/* AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the nearest audio event that a listener can hear and reports its
 * position. Events of the first mask take precedence over those of the second.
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
    char pad_0C[4];
    VEC3 pos;                       /* 0x10 */
    unsigned short flags;           /* 0x1C */
    unsigned char active;           /* 0x1E */
    char pad_1F;
} AudioEvent;

extern int D_L01_00279720;
extern AudioEvent D_L01_003B37B8[];

#define MAX_AUDIO_EVENTS 32

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int HasFlags(const AudioEvent *event, unsigned int mask)
{
    return (event->flags & mask) != 0;
}

/* An event counts as secondary only when the first mask did not select it. */
static __inline__ int IsSecondary(int primary, unsigned int flags, unsigned int mask)
{
    return (flags & mask) && !primary;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

int AudioEvent_CheckListener__FPC4VEC3ffP4VEC3UiUi(const VEC3 *listener, float rangeScale, float threshold, VEC3 *outPos, unsigned int mask, unsigned int lowMask)
{
    float nearest = 100000.0f;
    unsigned int count = 0;
    AudioEvent *found = 0;
    int foundPrimary = 0;
    unsigned int i;

    for (i = 0; i < MAX_AUDIO_EVENTS; i++) {
        AudioEvent *event = &D_L01_003B37B8[i];
        int primary;
        int secondary;
        float loudness;
        float distSq;
        float nearDistSq;
        float farDistSq;

        if (!event->active) {
            continue;
        }
        primary = HasFlags(event, mask);
        secondary = IsSecondary(primary, event->flags, lowMask);
        if (!primary && !secondary) {
            continue;
        }
        if (secondary && foundPrimary) {
            continue;
        }
        loudness = event->loudness;
        if (loudness < threshold) {
            continue;
        }
        distSq = DistanceSq(&event->pos, listener);
        nearDistSq = event->nearDistSq * rangeScale;
        farDistSq = event->farDistSq * rangeScale;
        if (distSq > farDistSq) {
            continue;
        }
        if (distSq > nearDistSq) {
            float heard = Lerp(loudness, 0.0f, (distSq - nearDistSq) / (farDistSq - nearDistSq));

            if (heard < threshold) {
                continue;
            }
        }
        if (distSq >= nearest) {
            if (secondary || foundPrimary) {
                continue;
            }
        }
        if (primary) {
            if (outPos == 0) {
                return 1;
            }
            foundPrimary = 1;
        }
        count++;
        nearest = distSq;
        found = event;
        if (count >= D_L01_00279720) {
            break;
        }
    }
    if (found != 0) {
        if (outPos != 0) {
            Copy(outPos, &found->pos);
        }
        return 1;
    }
    return 0;
}
