/* func_FE_088F18 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Classifies the object's child pointer (offset 0x54) against five global
 * handles and stores a small category code through the output pointer.
 * Stores 0 when the child is null.
 */

extern void *D_FE_0012BEB0;
extern void *D_FE_0012BEB8;
extern void *D_FE_0012BEC0;
extern void *D_FE_0012BEC8;
extern void *D_FE_0012BED0;

struct FE088Obj {
    unsigned char pad_00[0x54];  /* 0x00 */
    void *child;                 /* 0x54 */
};

void func_FE_088F18(struct FE088Obj *obj, int *result)
{
    void *child;

    if (obj == 0) {
        return;
    }
    if (result == 0) {
        return;
    }
    child = obj->child;
    if (child == 0) {
        *result = 0;
        return;
    }
    if (child == D_FE_0012BEB0) {
        *result = 1;
        return;
    }
    if (child == D_FE_0012BEB8) {
        *result = 2;
        return;
    }
    if (child == D_FE_0012BEC0) {
        *result = 3;
        return;
    }
    if (child == D_FE_0012BEC8) {
        *result = 4;
        return;
    }
    if (child == D_FE_0012BED0) {
        *result = 5;
        return;
    }
    *result = 6;
}
