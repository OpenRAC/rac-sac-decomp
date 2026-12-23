/* VehicleSection_SetContinuePoint__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a section the one to start from and puts the continue point a little way
 * from where the track enters it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ROW {
    VEC3 v;                         /* 0x00 */
    float w;                        /* 0x0C */
} ROW;

typedef struct MATRIX4 {
    ROW right;                      /* 0x00 */
    ROW forward;                    /* 0x10 */
    ROW up;                         /* 0x20 */
    ROW pos;                        /* 0x30 */
} MATRIX4;

/* The box a section of the track fills. */
typedef struct SectionVolume {
    int unk_00;                     /* 0x00 */
    MATRIX4 matrix;                 /* 0x04 */
} SectionVolume;

struct Moby;

typedef struct SectionParams {
    SectionVolume *volume;          /* 0x00 */
    struct Moby *next;              /* 0x04 */
    char pad_08[4];
    unsigned char group;            /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
} SectionParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    SectionParams *params;          /* 0x54 */
    char pad_58[4];
    unsigned int door;              /* 0x5C */
} Moby;

/* A global pointer to a section. */
typedef struct SectionPointer {
    Moby *moby;                     /* 0x00 */
} SectionPointer;

extern SectionPointer D_L08_001F07F8;   /* section to start from */
extern const ROW D_L08_00225CE0[2];  /* continue point offsets */
extern Moby *g_cvPMoby;
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const MATRIX4 *matrix, unsigned char index, unsigned int door, int save);

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The box a section of the track fills. */
static __inline__ const MATRIX4 *GetBox(const SectionParams *params)
{
    return &params->volume->matrix;
}

/* Way through a section, from its end to its start. */
static __inline__ void GetBackward(VEC3 *out, const SectionParams *params)
{
    Vec3Sub(out, &GetBox(params)->forward.v, &GetBox(params)->up.v);
}

/* Where the track enters a section. */
static __inline__ void GetSectionStart(VEC3 *out, const SectionParams *params)
{
    VEC3 offset;

    GetBackward(&offset, params);
    Vec3Add(out, &GetBox(params)->pos.v, &offset);
}

/* Placement of a section, moved to where the track enters it. */
static __inline__ void GetStartMatrix(MATRIX4 *out, const Moby *section)
{
    *out = section->matrix;
    GetSectionStart(&out->pos.v, section->params);
}

void VehicleSection_SetContinuePoint__FP4Moby(Moby *self)
{
    SectionParams *params = self->params;
    MATRIX4 matrix;

    D_L08_001F07F8.moby = self;
    GetStartMatrix(&matrix, self);
    if (params->unk_0D == 0)
        Vec3Add(&matrix.pos.v, &matrix.pos.v, &D_L08_00225CE0[0].v);
    else
        Vec3Add(&matrix.pos.v, &matrix.pos.v, &D_L08_00225CE0[1].v);
    LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(&matrix, 0, g_cvPMoby->door, 1);
}
