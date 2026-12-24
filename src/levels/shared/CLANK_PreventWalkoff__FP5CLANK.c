/* CLANK_PreventWalkoff__FP5CLANK -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts Clank back at his previous position when his next step would leave the
 * ground or drop more than a metre into water, and keeps his speed from falling
 * below a small minimum.
 * The two branches that put him back have the same body: the retail code itself holds
 * the position copy twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CLANK {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x12C];
    float speed;                            /* 0x168 */
    char pad_16C[0x4];
    VEC3 lastPos;                           /* 0x170 */
} CLANK;

extern int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC3 *pos, float range);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(CLANK *player, float *ground, float up, float down, float *water, int *status, VEC3 *normal);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CLANK_PreventWalkoff__FP5CLANK(CLANK *self)
{
    float distance;
    float ground;
    float water;
    int status;
    int result = PLAYER_distToGround__FPfP4VEC4f(&distance, &self->pos, 0.7f);

    if (result == 1 || result == 5 || result == 7) {
        CopyVec3(&self->pos, &self->lastPos);
        if (self->speed < 0.005f) {
            self->speed = 0.005f;
        }
    } else if (result == 2) {
        if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(self, &ground, 0.5f, 0.7f, &water, &status, 0) == 1
            || water - ground > 1.0f) {
            CopyVec3(&self->pos, &self->lastPos);
            if (self->speed < 0.005f) {
                self->speed = 0.005f;
            }
        }
    }
}
