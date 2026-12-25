/* Update__9QwarkFallf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the reduced gravity of a jump wear off once Qwark falls, then runs the common
 * part of the falling states.
 */

typedef struct QWARK {
    char pad_000[0xB0];
    float fallSpeed;                        /* 0x0B0 */
    char pad_0B4[0xA00];
    float gravityMod;                       /* 0xAB4 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkFall {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkFall;

extern void SharedUpdate__9QwarkFallf(QwarkFall *self, float time);

static __inline__ void RestoreGravityMod(QWARK *player)
{
    if (player->fallSpeed <= 0.0f && player->gravityMod > 0.0f) {
        player->gravityMod -= 0.00005f;
        if (player->gravityMod < 0.0f) {
            player->gravityMod = 0.0f;
        }
    }
}

void Update__9QwarkFallf(QwarkFall *self, float time)
{
    RestoreGravityMod(self->states->player);
    SharedUpdate__9QwarkFallf(self, time);
}
