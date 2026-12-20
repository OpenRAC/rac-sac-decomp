/* SecurityLaserRotating_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a rotating security laser: stops its beam, stops its positional
 * sound when the handle is still valid, and unlinks its list entry.
 */

struct Moby;

struct SecurityLaserLink {
    struct SecurityLaserLink *head;     /* 0x00 */
    char pad_04[0x10];
    struct SecurityLaserLink *tail;     /* 0x14 */
};

struct SecurityLaserRotating {
    char pad_00[0x4];
    char beam_04[0x120];                /* 0x04: SecurityLaserBeam */
    unsigned int sound_124;             /* 0x124 */
    char pad_128[0x134 - 0x128];
    struct SecurityLaserLink link_134;  /* 0x134 */
};

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

void SecurityLaserRotating_Term__FP4Moby(struct Moby *self)
{
    struct SecurityLaserRotating *laser = *(struct SecurityLaserRotating **)((char *)self + 0x58);
    struct SecurityLaserLink *link;

    SecurityLaserBeam_Stop__FP17SecurityLaserBeam(laser->beam_04);
    if (SOUND_IsHandleValid__FUi(laser->sound_124)) {
        SOUND_StopPositionalSound__FUib(laser->sound_124, 1);
        laser->sound_124 = 0;
    }
    link = &laser->link_134;
    if (link->tail != 0) {
        link->tail->head = link->head;
        if (link->head != 0) {
            link->head->tail = link->tail;
        }
        link->tail = 0;
    }
}
