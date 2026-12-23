/* func_L01_05E0C0 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a character a pumpkin or snowman mask when one of the two mask cheats is
 * on and the character can wear one.
 */

struct Moby;

enum {
    CHEAT_JACK_O_LANTERN = 12,
    CHEAT_FROSTY = 13
};

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int Mask_MobyCanWearMask__FP4Moby(struct Moby *moby);
extern void Mask_SpawnJackOLantern__FP4Moby(struct Moby *moby);
extern void Mask_SpawnFrosty__FP4Moby(struct Moby *moby);

void func_L01_05E0C0(struct Moby *moby)
{
    if (CHEAT_IsActive__FUi(CHEAT_JACK_O_LANTERN) || CHEAT_IsActive__FUi(CHEAT_FROSTY)) {
        if (Mask_MobyCanWearMask__FP4Moby(moby)) {
            if (CHEAT_IsActive__FUi(CHEAT_JACK_O_LANTERN)) {
                Mask_SpawnJackOLantern__FP4Moby(moby);
            } else {
                Mask_SpawnFrosty__FP4Moby(moby);
            }
        }
    }
}
