/* Lvl07PipeLid_DropClosed__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the lid of a pipe: closes the pipe it belongs to and records its door in
 * the global variables.
 */

typedef struct Moby Moby;

typedef struct PipeLidParams {
    Moby *pipe;                     /* 0x00 */
} PipeLidParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PipeLidParams *params;          /* 0x54 */
    char pad_58[4];
    unsigned int door;              /* 0x5C */
};

extern void Lvl07Pipe_Close__FP4Mobyb(Moby *pipe, int instant);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);

void Lvl07PipeLid_DropClosed__FP4Moby(Moby *self)
{
    self->mode = 1;
    Lvl07Pipe_Close__FP4Mobyb(self->params->pipe, 0);
    GLOBALVARS_SetDoorOpen__FUi(self->door);
}
