/* LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the sound a laser bolt is playing, if it has one.
 */

typedef struct LASERBOLTBASE_Actor {
    char pad_00[0x2C];
    int sound; /* 0x2C */
} LASERBOLTBASE_Actor;

struct LASERBOLTBASE_Config;

extern int G_invalidSoundHandle;

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void LASERBOLTBASE_ActorDestroy__FP19LASERBOLTBASE_ActorPC20LASERBOLTBASE_Config(
    LASERBOLTBASE_Actor *actor, const struct LASERBOLTBASE_Config *config)
{
    if (actor->sound != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(actor->sound, 1);
    }
}
