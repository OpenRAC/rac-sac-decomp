/* GenericTieForm_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the collision link of a generic tie object, enables its collision,
 * records in the flags whether the object is scaled and resets its color.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct GridLink {
    struct GridLink *next;          /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    Moby *owner;                    /* 0x10 */
    struct GridLink **previous;     /* 0x14 */
} GridLink;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    char pad_30[0x28];
    GridLink *link;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags_0 : 4;       /* 0x64 */
    unsigned int isStatic : 1;
    unsigned int flags_5 : 18;
    unsigned int isScaled : 1;
    unsigned int flags_24 : 8;
    char pad_68[4];
    unsigned int color;             /* 0x6C */
};

extern float fabsf(float x);
extern void GenericTieForm_EnableCollision__FP4Moby(Moby *self);

static __inline__ void InitLink(GridLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ int IsUnitLength(const VEC4 *v)
{
    if (!(fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

int GenericTieForm_Init__FP4Moby(Moby *self)
{
    InitLink(self->link, self);
    GenericTieForm_EnableCollision__FP4Moby(self);
    self->isStatic = 1;
    self->isScaled = !IsUnitLength(&self->forward);
    self->color = 0xFFFFFFFF;
    return 1;
}
