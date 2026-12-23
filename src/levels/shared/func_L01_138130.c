/* func_L01_138130 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether another moby may use this one: it must be active and not
 * in use by that same moby.
 */

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;                 /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                     /* 0x10 */
} MobyType;

typedef struct MobyState {
    struct Moby *user;                  /* 0x00 */
} MobyState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x14];
    MobyState *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                 /* 0x64 */
} Moby;

static __inline__ MobyState *GetState(const Moby *self)
{
    return (self->type->info->flags & 0x8000) ? self->state : 0;
}

int func_L01_138130(const Moby *self, const Moby *other)
{
    const Moby *user;

    if ((self->flags & 0x2F) != 1) {
        return 0;
    }
    user = GetState(self)->user;
    if (other != 0 && user != 0 && user == other) {
        return 0;
    }
    return 1;
}
