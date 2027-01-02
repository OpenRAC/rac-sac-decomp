/* PostAnim__17GCSHIP_DeathState -- 440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows and plays the explosions of the dying ship: their rate grows with the time, and
 * every explosion comes out of a random bone of the ship.
 */

/* Explosions per frame at the start and at the end of the 1.9 seconds. */
#define FIRST_RATE (15.0f * (1.0f / 25.0f))
#define LAST_RATE (60.0f * (1.0f / 25.0f))

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct GCSHIP_DeathState {
    void *vtable;                           /* 0x00 */
    float time;                             /* 0x04 */
    float explosions;                       /* 0x08 */
    float sounds;                           /* 0x0C */
} GCSHIP_DeathState;

typedef struct GCSHIP {
    Moby *moby;                             /* 0x00 */
} GCSHIP;

extern GCSHIP g_gcship;
extern int rand(void);
extern unsigned int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC4 *pos, unsigned int bone, int a, int b);
extern void MU_RandPointInSphere__FP4VEC3(VEC4 *out);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *pos);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int id, const VEC4 *pos, void *handle, int a, int b);

static __inline__ int RandomIndex(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    float x, y, z;

    x = b->x;
    out->x = a->x + x;
    y = b->y;
    out->y = a->y + y;
    z = b->z;
    out->z = a->z + z;
}

void PostAnim__17GCSHIP_DeathState(GCSHIP_DeathState *self)
{
    VEC4 pos;
    VEC4 bone;
    VEC4 offset;
    float rate = self->time * (1.0f / (1.9f * 25.0f)) * (LAST_RATE - FIRST_RATE) + FIRST_RATE;
    int count;

    self->explosions += rate;
    self->sounds += rate * 0.1f;
    count = self->explosions;
    if (count) {
        int bones;

        self->explosions -= count;
        bones = ANIM_GetBoneCount__FPC4Moby(g_gcship.moby);
        do {
            int index = RandomIndex(bones);

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(g_gcship.moby, &bone, index, 1, 0);
            MU_RandPointInSphere__FP4VEC3(&offset);
            Add(&pos, &bone, &offset);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(11, &pos);
        } while (--count);
        if (self->sounds >= 1.0f) {
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(3, &pos, 0, 0, 0);
            self->sounds -= 1.0f;
        }
    }
}
