/* End__18NinjaEnterSkylight -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the flag bit 0x400 on the ninja robot and notifies it that it has moved.
 */

struct NinjaBody {
    char pad_00[0x64];
    int flags;                  /* 0x64 */
};

struct NinjaOwner {
    char pad_00[0x10];
    struct NinjaBody *body;     /* 0x10 */
};

struct NinjaState {
    char pad_00[0x4];
    struct NinjaOwner *owner;   /* 0x4 */
};

extern void RobotNinja_Moved__FP4Moby(struct NinjaBody *body);

void End__18NinjaEnterSkylight(struct NinjaState *self)
{
    struct NinjaOwner *owner = self->owner;
    struct NinjaBody *body = owner->body;

    body->flags &= -0x401;
    RobotNinja_Moved__FP4Moby(body);
}
