/* Begin__10StrafeBack -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the player's travel direction spring straight away from the camera,
 * flattened on the ground, stops the spring and clears the field at 0xB0.
 * The y component is stored negated and then overwritten with zero, as the
 * retail code does.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_V4 {
    VEC4 pos;                   /* 0x00 */
    VEC4 target;                /* 0x10 */
    VEC4 velocity;              /* 0x20 */
    float params[3];            /* 0x30 */
} SPRING_V4;

typedef struct PLAYER {
    char pad_00[0xB0];
    float unk_B0;               /* 0xB0 */
    char pad_B4[0xBC - 0xB4];
    SPRING_V4 travel;           /* 0xBC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StrafeBack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} StrafeBack;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern VEC4 G_ZeroVector;
extern float sqrtf(float x);

static __inline__ float *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat[0];
    }
    return 0;
}

static __inline__ void Negate(VEC4 *out, const float *in)
{
    out->x = -in[0];
    out->y = -in[1];
    out->z = -in[2];
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        scale = 1.0f / sqrtf(lengthSq);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Begin__10StrafeBack(StrafeBack *self)
{
    PLAYER *player = self->machine->player;

    Negate(&player->travel.pos, GetCameraMatrix() + 8);
    player->travel.pos.y = 0.0f;
    Normalize(&player->travel.pos);
    Copy(&player->travel.target, &player->travel.pos);
    Copy(&player->travel.velocity, &G_ZeroVector);
    player->unk_B0 = 0.0f;
}
