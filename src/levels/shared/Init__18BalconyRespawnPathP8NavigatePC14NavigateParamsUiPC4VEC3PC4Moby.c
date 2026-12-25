/* Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores what the respawn path needs: navigation, animation, end point and
 * balcony, with both progress flags cleared.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;
typedef struct Moby Moby;
typedef struct StateMachine StateMachine;

typedef struct BalconyRespawnPath {
    char pad_00[0x04];
    StateMachine *machine;        /* 0x04 */
    char pad_08[0x04];
    Navigate *navigate;           /* 0x0C */
    const NavigateParams *params; /* 0x10 */
    unsigned int anim;            /* 0x14 */
    VEC3 target;                  /* 0x18 */
    const Moby *balcony;          /* 0x24 */
    unsigned char leaving;        /* 0x28 */
    unsigned char done;           /* 0x29 */
} BalconyRespawnPath;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby(BalconyRespawnPath *self,
    Navigate *navigate, const NavigateParams *params, unsigned int anim, const VEC3 *target, const Moby *balcony)
{
    self->navigate = navigate;
    self->params = params;
    self->anim = anim;
    self->balcony = balcony;
    self->leaving = 0;
    self->done = 0;
    CopyVector(&self->target, target);
}
