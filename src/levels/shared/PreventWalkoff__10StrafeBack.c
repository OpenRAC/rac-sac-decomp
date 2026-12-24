/* PreventWalkoff__10StrafeBack -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the player back where the movement step started when there is no safe
 * ground below, and keeps a minimum value in the field at 0x168.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x168 - 0x40];
    float unk_168;              /* 0x168 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    VEC4 *startPos;             /* 0x0C */
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StrafeBack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} StrafeBack;

extern int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC4 *pos, float range);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PreventWalkoff__10StrafeBack(StrafeBack *self)
{
    VEC4 *startPos = self->machine->startPos;
    PLAYER *player = self->machine->player;
    VEC4 *pos = &player->pos;
    float distance;
    int ground;

    ground = PLAYER_distToGround__FPfP4VEC4f(&distance, pos, 0.7f);
    if (ground == 1 || ground == 5) {
        Copy(pos, startPos);
        if (player->unk_168 < 0.005f) {
            player->unk_168 = 0.005f;
        }
    }
}
