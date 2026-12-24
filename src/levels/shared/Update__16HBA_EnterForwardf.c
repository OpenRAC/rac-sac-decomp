/* Update__16HBA_EnterForwardf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the henchbot at a point two units in front of the place it was put in
 * the level, then runs the ordinary go-to-target update.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Navigate;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0x14];
    struct Navigate *navigate;          /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    struct StateOwner *owner;           /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;              /* 0x04 */
} State;

extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC3 *pos, int now);
extern void Update__18HenchbotGoToTargetf(State *self, float dt);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void Update__16HBA_EnterForwardf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    struct Navigate *navigate = moby->navigate;
    const MATRIX4 *start = LEVEL_GetBackupMobyMatrix__FPC4Moby(moby);
    VEC3 target;

    AddScaled(&target, &start->row[3], &start->row[2], 2.0f);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
    Update__18HenchbotGoToTargetf(self, dt);
}
