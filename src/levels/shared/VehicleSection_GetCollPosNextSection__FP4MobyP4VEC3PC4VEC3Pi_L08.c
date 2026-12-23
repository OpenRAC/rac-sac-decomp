/* VehicleSection_GetCollPosNextSection__FP4MobyP4VEC3PC4VEC3Pi -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries a position that is about to leave a section over to the next one. Returns
 * 0 when there is no next section or the end is still far away.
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

/* Way through a section, from its start to its end. */
static __inline__ void GetForward(VEC3 *out, const SectionParams *params)
{
    Vec3Sub(out, &GetBox(params)->up.v, &GetBox(params)->forward.v);
}

/* Where the track leaves a section. */
static __inline__ void GetSectionEnd(VEC3 *out, const SectionParams *params)
{
    VEC3 offset;

    GetForward(&offset, params);
    Vec3Add(out, &GetBox(params)->pos.v, &offset);
}

/* Distance from the exit of one section to the entry of the one after it. */
static __inline__ void GetSectionOffset(VEC3 *out, const SectionParams *from, const Moby *to)
{
    VEC3 end;

    GetSectionEnd(&end, from);
    {
        VEC3 start;

        GetSectionStart(&start, to->params);
        Vec3Sub(out, &start, &end);
    }
}

static __inline__ float DistanceToEnd(const MATRIX4 *matrix, const VEC3 *pos)
{
    return matrix->pos.v.z + matrix->up.v.z - pos->z;
}

int VehicleSection_GetCollPosNextSection__FP4MobyP4VEC3PC4VEC3Pi(Moby *self, VEC3 *out, const VEC3 *pos, int *group)
{
    SectionParams *params = self->params;
    Moby *next = params->next;
    VEC3 offset;

    if (next == 0 || DistanceToEnd(&params->volume->matrix, pos) > 10.0f)
        return 0;
    GetSectionOffset(&offset, params, next);
    Vec3Add(out, pos, &offset);
    if (group != 0)
        *group = next->params->group;
    return 1;
}
