/* GadgetBotHelm_GoToHead__FP4MobyT0PC7MATRIX4 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a helm that is not tumbling any more to the head of a gadgebot: keeps
 * where it starts from and takes it out of the world grid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct HelmState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0x38];
    const struct Moby *owner;       /* 0x50 */
    VEC3 startPos;                  /* 0x54 */
    VEC3 startUp;                   /* 0x60 */
} HelmState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HelmState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern unsigned char D_L20_002069FC;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void GadgetBotHelm_GoToHead__FP4MobyT0PC7MATRIX4(Moby *self, const Moby *owner, const MATRIX4 *head)
{
    HelmState *state = self->state;

    if (self->mode != 0) {
        D_L20_002069FC = 1;
        state->owner = owner;
        self->mode = 2;
        self->timer = 0.0f;
        Copy(&state->startPos, &self->matrix.pos);
        Copy(&state->startUp, &self->matrix.up);
        UnlinkTransient(&state->link);
    }
}
