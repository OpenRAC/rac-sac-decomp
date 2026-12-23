/* func_L03_133DC8 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the update that belongs to the object's current state and returns its
 * result; unknown states give 0.
 */

typedef struct RailUser {
    char pad_00[0x40];
    int state;                              /* 0x40 */
} RailUser;

extern int func_L03_1339E0(RailUser *self);
extern int func_L03_1333E0(RailUser *self);
extern int func_L03_133BD8(RailUser *self);

int func_L03_133DC8(RailUser *self)
{
    switch (self->state) {
    case 0:
        return func_L03_1339E0(self);
    case 1:
        return func_L03_1333E0(self);
    case 2:
    case 3:
    case 4:
        return func_L03_133BD8(self);
    default:
        return 0;
    }
}
