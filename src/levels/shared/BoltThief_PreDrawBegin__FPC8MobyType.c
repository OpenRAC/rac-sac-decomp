/* BoltThief_PreDrawBegin__FPC8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out for every active bolt thief whether it is on screen and whether it
 * is only partly so, by testing a large and a small sphere.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x3C - 0x10];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct BoltThiefState {
    char pad_00[0xC9];
    unsigned char visible;      /* 0xC9 */
    unsigned char partlyHidden; /* 0xCA */
} BoltThiefState;

extern unsigned char DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);

void BoltThief_PreDrawBegin__FPC8MobyType(const MobyType *type)
{
    Moby *moby;

    for (moby = type->mobys; moby != type->mobys + type->numMobys; moby++) {
        if ((moby->flags & 0x2F) == 1) {
            BoltThiefState *state = moby->state;

            state->visible = DISPLAY_IsSphereVisible__FPC4VEC3f(&moby->pos, 0.75f);
            state->partlyHidden = state->visible && !DISPLAY_IsSphereVisible__FPC4VEC3f(&moby->pos, 0.375f);
        }
    }
}
