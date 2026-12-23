/* Thumper_Update__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the linked moby alerted to the player's position and destroys the
 * thumper once its life time, if it has one, has run out.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct ThumperParams {
    Moby *target;   /* 0x00 */
    Moby *wave;     /* 0x04 */
    float lifeTime; /* 0x08 */
} ThumperParams;

struct Moby {
    char pad_00[0x54];
    ThumperParams *params; /* 0x54 */
    char pad_58[0x18];
    float timer; /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Thumper_Update__FP4Mobyf(Moby *self, float dt)
{
    ThumperParams *params = self->params;

    Alert_SetAlerted__FP4MobyPC4VEC3(params->target, &g_pActivePlayer->pos);
    if (params->lifeTime != 0.0f) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
