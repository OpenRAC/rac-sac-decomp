/* TimedButtonController_GetAbsoluteBeatValue__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position of the current song in beats, two per second, less a
 * small delay; 0 when no song plays. A zero offset is added to the time first.
 */

typedef struct SoundStreamInstance {
    void *unk_00;                           /* 0x00 */
    void *channel;                          /* 0x04 */
    float time;                             /* 0x08 */
} SoundStreamInstance;

extern SoundStreamInstance *D_L02_0021239C;

float TimedButtonController_GetAbsoluteBeatValue__Fv(void)
{
    if (D_L02_0021239C != 0) {
        return (D_L02_0021239C->time + 0.0f + -0.06f) * 2.0f;
    }
    return 0.0f;
}
