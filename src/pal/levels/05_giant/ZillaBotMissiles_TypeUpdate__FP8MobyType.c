/* ZillaBotMissiles_TypeUpdate__FP8MobyType -- 516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the missile barrage: draws the reticle under the player and drops the next waiting missile above him each time
 * the timer runs out, until all six have been used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;

typedef struct MissileState {
    char pad_00[0xC];
    int sound;              /* 0x0C */
} MissileState;

typedef struct Moby {
    MATRIX4 mat;
    void *type;             /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    void *state;            /* 0x58 */
    char pad_5C[8];
    int flags;              /* 0x64 */
} Moby;

typedef struct MissileBarrage {
    float timer;            /* 0x00 */
    unsigned int next;      /* 0x04 */
    Moby *missiles[6];      /* 0x08 */
    unsigned char active;   /* 0x20 */
} MissileBarrage;

typedef struct ActivePlayer { Moby *moby; } ActivePlayer;

struct MobyType;

extern MissileBarrage D_L05_003378D0;
extern const MATRIX4 g_identityMatrix;
extern ActivePlayer g_pActivePlayer;
extern void ZillaBot_DrawReticleUnderPlayer__Fv(void);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Mat4Copy(MATRIX4 *out, const MATRIX4 *m)
{
    out->at.x = m->at.x;
    out->at.y = m->at.y;
    out->at.z = m->at.z;
    out->at.w = m->at.w;
    out->left.x = m->left.x;
    out->left.y = m->left.y;
    out->left.z = m->left.z;
    out->left.w = m->left.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

void ZillaBotMissiles_TypeUpdate__FP8MobyType(struct MobyType *type)
{
    MissileBarrage *barrage = &D_L05_003378D0;

    if (barrage->active) {
        ZillaBot_DrawReticleUnderPlayer__Fv();
        barrage->timer -= 1.0f / 25.0f;
        if (!(barrage->timer > 0.0f)) {
            Moby *moby = barrage->missiles[barrage->next];

            if (moby != 0 && moby->mode == 1) {
                MissileState *state = moby->state;

                Mat4Copy(&moby->mat, &g_identityMatrix);
                Vec3Copy((VEC3 *)&moby->mat.pos, (const VEC3 *)&g_pActivePlayer.moby->mat.pos);
                moby->mode = 2;
                moby->mat.left.x = 5.0f;
                moby->mat.up.y = 0.0f;
                moby->mat.up.z = 5.0f;
                moby->mat.at.y = -5.0f;
                moby->mat.at.z = 0.0f;
                moby->mat.pos.y += 18.0f;
                moby->flags &= ~0x20;
                moby->flags &= ~0x10;
                state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xDE9FDF43, 0x1EC595FF, &moby->mat.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                barrage->timer = 0.175f;
                barrage->next++;
                if (barrage->next >= 6)
                    barrage->active = 0;
            } else {
                barrage->active = 0;
            }
        }
    }
}
