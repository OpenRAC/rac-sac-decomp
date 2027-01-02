/* func_L03_1464F0 -- 1380 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances one segment of a beam: its sideways offset drifts between random targets, while its phase timer drives
 * appearing, waiting for its turn and finishing. Returns 1 when the segment is done.
 * The retail code tests phases 0 and 1 separately although both do the same, stores the full time once more when
 * phase 5 ends, and sets the drifting state to 1 again when the new hold time is not positive.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06F878.c.
 */
typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    unsigned int segmentCount;  /* 0x00 */
    char pad_04[0x20];
    int order;                  /* 0x24 */
    char pad_28[4];
    float rangeY;               /* 0x2C */
    float rangeX;               /* 0x30 */
    float minHold;              /* 0x34 */
    float maxHold;              /* 0x38 */
    float minRate;              /* 0x3C */
    float maxRate;              /* 0x40 */
} BeamStyle;

typedef struct {
    char pad_00[8];
    float time;                 /* 0x08 */
    VEC2 from;                  /* 0x0C */
    VEC2 to;                    /* 0x14 */
    float blend;                /* 0x1C */
    float rate;                 /* 0x20 */
    unsigned char phase;        /* 0x24 */
    signed char index;          /* 0x25 */
    unsigned char nextPhase;    /* 0x26 */
    signed char drifting;       /* 0x27 */
} BeamSegment;

typedef struct {
    signed char value;
} BeamHead;

typedef struct {
    char pad_00[0x20];
    BeamStyle *style;           /* 0x20 */
    char pad_24[4];
    VEC2 offset;                /* 0x28 */
    char pad_30;
    unsigned char step;         /* 0x31 */
    char pad_32;
    BeamHead head;              /* 0x33 */
} Beam;

extern int rand(void);
extern float floorf(float x);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ void Copy(VEC2 *out, const VEC2 *in)
{
    out->x = in->x;
    out->y = in->y;
}

static __inline__ void Advance(BeamSegment *segment, float step)
{
    segment->time += step;
    if (segment->time > 1.0f) {
        segment->time = 1.0f;
    }
}

static __inline__ float OffsetX(BeamSegment *segment)
{
    if (segment->drifting > 0) {
        return (segment->to.x - segment->from.x) * segment->blend + segment->from.x;
    }
    return segment->from.x;
}

static __inline__ float OffsetY(BeamSegment *segment)
{
    if (segment->drifting > 0) {
        return (segment->to.y - segment->from.y) * segment->blend + segment->from.y;
    }
    return segment->from.y;
}

static __inline__ void Drift(BeamSegment *segment, BeamStyle *style)
{
    if (segment->drifting == 1) {
        segment->blend += segment->rate;
        if (segment->blend > 1.0f) {
            segment->blend = 1.0f;
        }
        if (segment->blend == 1.0f) {
            Copy(&segment->from, &segment->to);
            segment->rate = RandomRange(style->minRate, style->maxRate);
            segment->to.x = RandomRange(-style->rangeX, style->rangeX);
            segment->to.y = RandomRange(-style->rangeY, style->rangeY);
            segment->blend = RandomRange(style->minHold, style->maxHold);
            if (segment->blend <= 0.0f) {
                segment->drifting = 1;
                segment->blend = 1.0f;
            } else {
                segment->drifting = 0;
            }
        }
    } else if (segment->drifting == 0) {
        segment->blend -= 1.0f / 25.0f;
        if (segment->blend <= 0.0f) {
            segment->blend = 0.0f;
            segment->drifting = 1;
        }
    }
}

static __inline__ int IsTurn(BeamHead head, BeamStyle *style, BeamSegment *segment)
{
    int turn = 0;
    unsigned int half;

    if (style->order == 2) {
        if (head.value == segment->index || head.value == style->segmentCount - segment->index - 1) {
            turn = 1;
        }
    } else if (style->order == 3) {
        half = (unsigned int)(style->segmentCount * 0.5f);
        if (segment->index == half + head.value || segment->index == half - head.value - 1) {
            turn = 1;
        }
    } else {
        if (head.value >= segment->index) {
            turn = 1;
        }
    }
    return turn;
}

int func_L03_1464F0(Beam *beam, BeamSegment *segment, float dt)
{
    BeamStyle *style = beam->style;

    Drift(segment, style);
    if (segment->phase == 0) {
        segment->time += dt * style->segmentCount;
        if (segment->time >= 1.0f) {
            beam->step = (int)floorf(segment->time);
            segment->time = 1.0f;
            segment->phase = 2;
        }
    } else if (segment->phase == 1) {
        segment->time += dt * style->segmentCount;
        if (segment->time >= 1.0f) {
            beam->step = (int)floorf(segment->time);
            segment->time = 1.0f;
            segment->phase = 2;
        }
    } else if (segment->phase == 5) {
        Advance(segment, dt);
        if (segment->time == 1.0f) {
            segment->time = 1.0f;
            segment->phase = 2;
            beam->step++;
        }
    } else if (segment->phase == 2) {
        if (beam->head.value < 0) {
            return 0;
        }
        if (IsTurn(beam->head, style, segment)) {
            segment->phase = segment->nextPhase;
            segment->time = 0.0f;
        }
        return 0;
    } else if (segment->phase == 6) {
        Advance(segment, dt);
        if (segment->time == 1.0f) {
            return 1;
        }
    } else if (segment->phase == 3) {
        Advance(segment, dt * style->segmentCount);
        if (segment->time == 1.0f) {
            beam->step = 1;
            beam->offset.x = OffsetX(segment);
            beam->offset.y = OffsetY(segment);
            return 1;
        }
    } else if (segment->phase == 4) {
        Advance(segment, dt * style->segmentCount);
        if (segment->time == 1.0f) {
            return 1;
        }
    } else if (segment->phase == 7) {
        return 1;
    }
    return 0;
}
