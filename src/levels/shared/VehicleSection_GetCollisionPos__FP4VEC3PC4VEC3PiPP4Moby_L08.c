/* VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps a position near the edge of the current track section to the same place
 * in the next or previous section, and reports that section. Returns 0, with the
 * position unchanged, when no neighbour is close.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

/* One axis of a section's box; the last word is not used here. */
typedef struct SectionVector {
    VEC3 v;                         /* 0x00 */
    float w;                        /* 0x0C */
} SectionVector;

typedef struct SectionBox {
    SectionVector side;             /* 0x00 */
    SectionVector start;            /* 0x10 */
    SectionVector extent;           /* 0x20 */
    SectionVector center;           /* 0x30 */
} SectionBox;

typedef struct SectionShape {
    char pad_00[4];
    SectionBox box;                 /* 0x04 */
} SectionShape;

typedef struct VehicleSection {
    const SectionShape *shape;      /* 0x00 */
    struct Moby *next;              /* 0x04 */
    char pad_08[4];
    unsigned char index;            /* 0x0C */
} VehicleSection;

typedef struct Moby {
    char pad_00[0x54];
    VehicleSection *section;        /* 0x54 */
} Moby;

typedef struct SectionPointer {
    Moby *moby;                     /* 0x00 */
} SectionPointer;

extern SectionPointer g_vsPCurrentSection;
extern SectionPointer D_L08_001F07F4;   /* the section before the current one */

static __inline__ const SectionBox *GetBox(const VehicleSection *section)
{
    return &section->shape->box;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void GetForward(VEC3 *out, const VehicleSection *section)
{
    Vec3Sub(out, &GetBox(section)->extent.v, &GetBox(section)->start.v);
}

static __inline__ void GetBackward(VEC3 *out, const VehicleSection *section)
{
    Vec3Sub(out, &GetBox(section)->start.v, &GetBox(section)->extent.v);
}

/* Where the track leaves a section. */
static __inline__ void GetExit(VEC3 *out, const VehicleSection *section)
{
    VEC3 offset;

    GetForward(&offset, section);
    Vec3Add(out, &GetBox(section)->center.v, &offset);
}

/* Where the track enters a section. */
static __inline__ void GetEntry(VEC3 *out, const VehicleSection *section)
{
    VEC3 offset;

    GetBackward(&offset, section);
    Vec3Add(out, &GetBox(section)->center.v, &offset);
}

/* Distance from the exit of one section to the entry of the one after it. */
static __inline__ void GetSectionOffset(VEC3 *out, const Moby *from, const Moby *to)
{
    VEC3 exit;

    GetExit(&exit, from->section);
    {
        VEC3 entry;

        GetEntry(&entry, to->section);
        Vec3Sub(out, &entry, &exit);
    }
}

int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *index,
                                                            Moby **section)
{
    VehicleSection *current = g_vsPCurrentSection.moby->section;
    const SectionBox *box = &current->shape->box;

    if (pos->z > box->center.v.z + box->extent.v.z) {
        if (current->next != 0) {
            VEC3 offset;

            GetSectionOffset(&offset, g_vsPCurrentSection.moby, current->next);
            Vec3Add(out, pos, &offset);
            if (index != 0)
                *index = current->next->section->index;
            if (section != 0)
                *section = current->next;
            return 1;
        }
    }
    if (pos->z < box->center.v.z - box->extent.v.z) {
        VEC3 offset;

        GetSectionOffset(&offset, D_L08_001F07F4.moby, g_vsPCurrentSection.moby);
        Vec3Sub(out, pos, &offset);
        if (index != 0)
            *index = D_L08_001F07F4.moby->section->index;
        if (section != 0)
            *section = D_L08_001F07F4.moby;
        return 1;
    }
    Vec3Copy(out, pos);
    if (index != 0)
        *index = current->index;
    if (section != 0)
        *section = g_vsPCurrentSection.moby;
    return 0;
}
