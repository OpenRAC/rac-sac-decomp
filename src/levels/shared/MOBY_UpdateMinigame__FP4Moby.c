/* MOBY_UpdateMinigame__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the update handler of the object type with the frame time.
 */

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x1C];
    void (*update)(Moby *, float);      /* 0x1C */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
};

typedef struct Ape {
    int frame;                          /* 0x00 */
    float deltaTime;                    /* 0x04 */
} Ape;

extern Ape *Inst__3Ape(void);

void MOBY_UpdateMinigame__FP4Moby(Moby *moby)
{
    MobyType *type = moby->type;

    type->update(moby, Inst__3Ape()->deltaTime);
}
