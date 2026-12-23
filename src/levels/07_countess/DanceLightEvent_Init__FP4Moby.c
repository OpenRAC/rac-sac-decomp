/* DanceLightEvent_Init__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the six link slots of the dance light event, then resets its
 * position to the zero vector and clears its sound handle.
 *
 * Adapted from DanceChefEvent_Init__FP4Moby (rac-sac-decomp src/levels/07_countess/DanceChefEvent_Init__FP4Moby.c).
 */

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Vec3 {
    float x, y, z;
};

extern struct Vec3 g_zeroVec3;
typedef struct SoundHandle {
    int id;
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;

struct Runtime {
    char pad_00[0x18];
    struct Vec3 position;   /* 0x18 */
    SoundHandle sound_handle; /* 0x24 */
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
    struct Runtime *runtime_data;
};

static __inline__ void CopyVec3(struct Vec3 *out, const struct Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int DanceLightEvent_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0xC), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x10), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x14), 0);
    CopyVec3(&runtime->position, &g_zeroVec3);
    runtime->sound_handle = G_invalidSoundHandle;
    return 1;
}
