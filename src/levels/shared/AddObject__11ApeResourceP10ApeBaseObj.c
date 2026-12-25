/* AddObject__11ApeResourceP10ApeBaseObj -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the object to the array of the resource singleton. Static method:
 * the object is its only argument. The index that Append returns is dropped.
 */

struct ApeBaseObj;
struct ApeResource;

extern struct ApeResource *GetSingleton__11ApeResource(void);
extern int Append__t9ApeTArray1ZP10ApeBaseObjRCP10ApeBaseObj(struct ApeResource *self,
    struct ApeBaseObj *const *value);

void AddObject__11ApeResourceP10ApeBaseObj(struct ApeBaseObj *object)
{
    Append__t9ApeTArray1ZP10ApeBaseObjRCP10ApeBaseObj(GetSingleton__11ApeResource(), &object);
}
