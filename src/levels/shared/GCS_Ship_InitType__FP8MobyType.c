/* GCS_Ship_InitType__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the one ship object of the space combat game and marks it with a flag.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
} MobyType;

typedef struct GCSHIP {
    Moby *moby;                             /* 0x00 */
} GCSHIP;

/* A second global that holds the ship object. */
typedef struct MobyRef {
    Moby *moby;                             /* 0x00 */
} MobyRef;

extern GCSHIP g_gcship;
extern MobyRef g_gcship_moby;

void GCS_Ship_InitType__FP8MobyType(MobyType *type)
{
    Moby *moby = type->mobys;

    g_gcship.moby = moby;
    g_gcship_moby.moby = type->mobys;
    moby->flags |= 0x10;
}
