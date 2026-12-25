/* PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the ground animation that fits the player's speed, from the given
 * entry of the move table or, for a negative index, by searching the table.
 * Blends to it when it is new, otherwise adjusts the playing rate to the
 * speed. Returns 1 when an animation was chosen.
 * The code that starts a new animation is written in both arms of the search,
 * and the second arm computes the rate even when a new animation starts and
 * does not use it.
 */

typedef struct {
    float startSpeed;           /* 0x00 */
    float endSpeed;             /* 0x04 */
    unsigned int anim;          /* 0x08 */
    char pad_0C[0x0C];
    int transition;             /* 0x18 */
} PLAYER_GROUND_MOVES;

typedef struct {
    char pad_00[0x10];
    float rate;                 /* 0x10 */
} ANIM_Mixer;

typedef struct {
    char pad_00[0x48];
    ANIM_Mixer *mixer;          /* 0x48 */
} Moby;

typedef struct {
    char pad_00[0x168];
    float groundSpeed;          /* 0x168 */
    char pad_16C[0xF4];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x158];
    unsigned int groundAnim;    /* 0x3BC */
} PLAYER;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(const ANIM_Mixer *mixer);
extern float PLAYER_FindAnimTransStartFrame__FUiUiiiP4MobyPC19PLAYER_GROUND_MOVES(
    unsigned int from, unsigned int to, int index, int transition, Moby *moby, const PLAYER_GROUND_MOVES *moves);

static __inline__ float InverseLerp(float from, float to, float value)
{
    float offset = value - from;
    float range = to - from;

    return offset / range;
}

static __inline__ void BlendGroundAnim(PLAYER *self, unsigned int anim, float start)
{
    self->groundAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, anim, 0.1f, 0, 1, start);
}

int PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(
    PLAYER *self, const PLAYER_GROUND_MOVES *moves, float maxSpeed, float minSpeed, int index)
{
    float speed = self->groundSpeed;
    const PLAYER_GROUND_MOVES *move;
    unsigned int i;

    if (speed < minSpeed) {
        return 0;
    }
    if (speed > maxSpeed) {
        speed = maxSpeed;
    }

    if (index >= 0) {
        move = &moves[index];
        if (self->groundAnim != move->anim) {
            BlendGroundAnim(self, move->anim, 0.0f);
            return 1;
        }
        if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer)) {
            if (move->startSpeed < speed) {
                self->moby->mixer->rate = (move->endSpeed / move->startSpeed - 1.0f) * InverseLerp(move->startSpeed, move->endSpeed, speed) + 1.0f;
            } else {
                self->moby->mixer->rate = InverseLerp(move[-1].startSpeed, move->startSpeed, speed);
            }
        }
        return 1;
    }

    for (i = 1; i < 3; i++) {
        move = &moves[i];
        if (speed <= move->endSpeed) {
            if (move->startSpeed < speed) {
                if (self->groundAnim != move->anim) {
                    float start = PLAYER_FindAnimTransStartFrame__FUiUiiiP4MobyPC19PLAYER_GROUND_MOVES(
                        self->groundAnim, move->anim, i, move->transition, self->moby, moves);
                    BlendGroundAnim(self, move->anim, start);
                } else if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer)) {
                    self->moby->mixer->rate = (move->endSpeed / move->startSpeed - 1.0f) * InverseLerp(move->startSpeed, move->endSpeed, speed) + 1.0f;
                }
                return 1;
            } else {
                float rate = InverseLerp(move[-1].startSpeed, move->startSpeed, speed);

                if (self->groundAnim != move->anim) {
                    float start = PLAYER_FindAnimTransStartFrame__FUiUiiiP4MobyPC19PLAYER_GROUND_MOVES(
                        self->groundAnim, move->anim, i, move->transition, self->moby, moves);
                    BlendGroundAnim(self, move->anim, start);
                } else if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer)) {
                    self->moby->mixer->rate = rate;
                }
                return 1;
            }
        }
    }
    return 0;
}
