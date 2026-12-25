/* Update__18GCP_KnockbackStateP16GiantClankPlayer -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Knockback of the giant Clank: while the timer runs the stick values are steered
 * along the knockback direction; then the recovery animation plays and the state ends with it.
 * The raw direction written to the stick first is replaced by the one made from its yaw.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MoveParams {
    int w[7];
} MoveParams;

typedef struct GiantClankPlayer {
    char pad_000[0xB3C];
    float stickLength;              /* 0xB3C */
    VEC2 stick;                     /* 0xB40 */
    float stickYaw;                 /* 0xB48 */
    char pad_B4C[0x24];
    MoveParams move;                /* 0xB70 */
} GiantClankPlayer;

typedef struct KnockbackState {
    int unk_00;
    VEC3 direction;     /* 0x04 */
    int timer;          /* 0x10 */
} KnockbackState;

extern MoveParams D_L05_002381D8;
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern int GCP_AnimIsDone__FP16GiantClankPlayer(GiantClankPlayer *player);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *player, const VEC3 *direction);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void SteerAlong(GiantClankPlayer *player, const VEC3 *direction)
{
    float yaw;
    float cosine;
    float sine;

    player->stick.x = direction->x;
    player->stick.y = direction->z;
    yaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(player, direction);
    player->stickLength = 1.0f;
    player->stickYaw = yaw;
    cosine = cosf(yaw);
    sine = SinFromCos(yaw, cosine);
    player->stick.y = sine;
    player->stick.x = cosine;
}

int Update__18GCP_KnockbackStateP16GiantClankPlayer(KnockbackState *self, GiantClankPlayer *player)
{
    self->timer--;
    if (self->timer > 0) {
        SteerAlong(player, &self->direction);
    } else {
        if (self->timer == 0) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x14, 0.0f, 0.15f);
            player->move = D_L05_002381D8;
        }
        if (GCP_AnimIsDone__FP16GiantClankPlayer(player)) {
            return 0;
        }
    }
    return -1;
}
