/* Arena5AlertButton_Update__FP4Mobyf -- 1780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the alert button: raises and lowers it with its collision box, fades
 * its blend in and out, and while the alert is on spins it with a pulsing
 * coloured light until the timer ends.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                 /* 0x0C */
    int unk_10;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;       /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ButtonState {
    WorldGridTransientLink link;    /* 0x00 */
    float blend;                    /* 0x18 */
    float raisedHeight;             /* 0x1C */
    int colorIndex;                 /* 0x20 */
    float pulse;                    /* 0x24 */
    float pulseRate;                /* 0x28 */
    MATRIX4 matrix;                 /* 0x2C */
    float angle;                    /* 0x6C */
    unsigned int sound;             /* 0x70 */
} ButtonState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    ButtonState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    unsigned int color;         /* 0x68 */
    char pad_6C[4];
    float timer;                /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
};

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_UpVector;
extern unsigned int D_L25_002D5CB8[];
extern unsigned int D_L25_002D5CC0[];
extern unsigned int D_L25_002D5CC8[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC3 *pos, unsigned int color, float radius);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ unsigned int CollisionAttributes(const Moby *self)
{
    MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1;
    int bit;

    if (form->unk_0C != 0) {
        attributes |= 0x80;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    bit = (self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ int GridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void RemoveLink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void MoveLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                unsigned int attributes, int grid)
{
    RemoveLink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner)) {
        MoveLink(link, (VEC3 *)&min, (VEC3 *)&max, attributes, GridIndex((VEC3 *)&min, (VEC3 *)&max));
    } else {
        RemoveLink(link);
    }
}

static __inline__ void VEC3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void MATRIX4_Copy(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void WrapRange(float *value, const float *low, const float *high)
{
    if (*value < *low) {
        *value = *high - (*low - *value);
    } else if (*value > *high) {
        *value = *low + (*value - *high);
    }
}

static __inline__ void RotateAroundAxis(MATRIX4 *matrix, const VEC3 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(matrix, axis->x, axis->y, axis->z, angle);
}

void Arena5AlertButton_Update__FP4Mobyf(Moby *self, float dt)
{
    ButtonState *state = self->state;

    self->flags |= 0x40;
    self->color = D_L25_002D5CB8[state->colorIndex];
    switch (self->mode) {
    case 0:
    case 1:
        break;
    case 4:
        state->blend += 1.0f / 25.0f;
        if (state->blend >= 1.0f) {
            state->blend = 1.0f;
            self->mode = 6;
        }
        break;
    case 5:
        state->blend -= 1.0f / 25.0f;
        if (state->blend <= 0.0f) {
            state->blend = 0.0f;
            if (self->phase != 0) {
                self->mode = 3;
            } else {
                self->mode = 0;
            }
        }
        break;
    case 6:
        UpdateLink(&state->link, CollisionAttributes(self));
        self->matrix.pos.y += 1.0f / 25.0f;
        if (self->matrix.pos.y >= state->raisedHeight) {
            self->matrix.pos.y = state->raisedHeight;
            self->mode = 1;
        }
        break;
    case 7:
        UpdateLink(&state->link, CollisionAttributes(self));
        self->matrix.pos.y -= 1.0f / 25.0f;
        if (self->matrix.pos.y <= state->raisedHeight - 1.0f) {
            self->matrix.pos.y = state->raisedHeight - 1.0f;
            self->mode = 5;
        }
        break;
    case 2: {
        VEC3 pos;

        state->pulse += state->pulseRate;
        if (state->pulse > 1.0f) {
            state->pulse = 1.0f;
            state->pulseRate = -state->pulseRate;
        } else if (state->pulse < 0.0f) {
            state->pulse = 0.0f;
            state->pulseRate = -state->pulseRate;
        }
        state->angle += 6.2831855f * (1.0f / 25.0f);
        {
            float low = -3.14159274f;
            float high = 3.14159274f;

            WrapRange(&state->angle, &low, &high);
        }
        VEC3_Copy(&pos, (VEC3 *)&self->matrix.pos);
        MATRIX4_Copy(&self->matrix, &state->matrix);
        RotateAroundAxis(&self->matrix, &G_UpVector, state->angle);
        VEC3_Copy((VEC3 *)&self->matrix.pos, &pos);
        self->color = COLOR_Lerp__FUiUif(D_L25_002D5CC0[state->colorIndex], D_L25_002D5CC8[state->colorIndex],
                                         state->pulse);
        LIGHT_DynamicPointLight__FPC4VEC3Uif((VEC3 *)&self->matrix.pos, self->color, state->pulse * 20.0f + 1.0f);
        self->timer -= 1.0f;
        if (self->timer == 0.0f) {
            self->timer = 250.0f;
            self->mode = 7;
            MATRIX4_Copy(&self->matrix, &state->matrix);
            MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 0);
            MOBY_StopSound__FUi(state->sound);
        }
        break;
    }
    case 3:
        self->timer -= 1.0f;
        if (self->timer < 0.0f) {
            self->mode = 4;
        }
        break;
    }
}
