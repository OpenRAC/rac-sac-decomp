/* SecurityLaserSwinging_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a swinging security laser: stops its beam, stops its positional
 * sound when the handle is still valid, and unlinks its list entry.
 */

struct Moby;

struct SecurityLaserLink {
    struct SecurityLaserLink *head;     /* 0x00 */
    char pad_04[0x10];
    struct SecurityLaserLink *tail;     /* 0x14 */
};

struct SecurityLaserSwinging {
    char pad_00[0x4];
    char beam_04[0x114];                /* 0x04: SecurityLaserBeam */
    struct SecurityLaserLink link_118;  /* 0x118 */
    char pad_130[0x16C - 0x130];
    unsigned int sound_16C;             /* 0x16C */
};

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

void SecurityLaserSwinging_Term__FP4Moby(struct Moby *self)
{
    struct SecurityLaserSwinging *laser = *(struct SecurityLaserSwinging **)((char *)self + 0x58);
    struct SecurityLaserLink *link;

    SecurityLaserBeam_Stop__FP17SecurityLaserBeam(laser->beam_04);
    if (SOUND_IsHandleValid__FUi(laser->sound_16C)) {
        SOUND_StopPositionalSound__FUib(laser->sound_16C, 1);
        laser->sound_16C = 0;
    }
    link = &laser->link_118;
    if (link->tail != 0) {
        link->tail->head = link->head;
        if (link->head != 0) {
            link->head->tail = link->tail;
        }
        link->tail = 0;
    }
}
