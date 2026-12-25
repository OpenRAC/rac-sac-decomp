/* End__5Glide -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the glide: starts the wait time and notes that Clank has glided.
 */

typedef struct GlidePlayer {
    char pad_0000[0x94];
    unsigned int buttons;    /* 0x94 */
    char pad_0098[0x115B];
    unsigned char hasGlided; /* 0x11F3 */
} GlidePlayer;

typedef struct GlideMachine {
    char pad_00[0x10];
    GlidePlayer *player; /* 0x10 */
} GlideMachine;

typedef struct Glide {
    char pad_00[0x4];
    GlideMachine *machine; /* 0x4 */
    char pad_08[0x4];
    float cooldown;        /* 0xC */
} Glide;

void End__5Glide(Glide *self)
{
    GlidePlayer *player = self->machine->player;

    self->cooldown = 2.0f;
    player->hasGlided = 1;
}
