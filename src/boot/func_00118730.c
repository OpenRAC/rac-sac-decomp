/* func_00118730 -- 1224 bytes.
 *
 * Tells whether a thrown object can be caught by a handler, given the
 * type_info of the handler, the type_info of the object and the object
 * pointer. Equal types return the pointer itself, a class type returns the
 * pointer adjusted to the requested base, and pointer types are compared
 * level by level with their const and volatile bits, with void as target of
 * any object pointer. Returns 0 when the types do not fit.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__throw_type_match_rtti.c.
 */

typedef struct {
    short delta;
    short index;
    void *(*fn)(void);
} TypeSlot;

typedef struct {
    short delta;
    short index;
    void *(*fn)(void *self, const void *desired, int require_public, void *objptr, const void *sub, void *subptr);
} CastSlot;

typedef struct {
    TypeSlot type;
    TypeSlot destroy;
    CastSlot dcast;
} TypeInfoTable;

/* type_info; the last two members belong to its pointer and attribute classes. */
typedef struct TypeInfo {
    const char *name;
    const TypeInfoTable *vtable;
    const struct TypeInfo *type;
    int cv;
} TypeInfo;

enum { TYPE_CONST = 1, TYPE_VOLATILE = 2 };

extern int func_00115900(const void *a, const void *b);
extern void *func_00118D10(void *(*getobj)(void), void *(*getdesired)(void), int require_public,
                            void *objptr, void *(*getsub)(void), const void *subptr);
extern void *func_00115F60(void);
extern void *func_001193A8(void);
extern void *func_001192C8(void);
extern void *func_00115D80(void);
extern void *func_00119418(void);
extern void *func_00118DC0(void);

/* The nonzero type_info t seen as the class that the accessor describes, or 0. */
#define DYNAMIC_CAST(t, accessor)                                                                        \
    func_00118D10((t)->vtable->type.fn, accessor, 1, (char *)(t) + (t)->vtable->type.delta, func_00115F60, \
                   (t))

#define CAST_TYPE(to, t, accessor)            \
    if ((t) == 0)                             \
        (to) = 0;                             \
    else                                      \
        (to) = DYNAMIC_CAST(t, accessor)

void *func_00118730(const TypeInfo *catch_type, const TypeInfo *throw_type, void *objptr)
{
    void *new_objptr;
    const TypeInfo *user;
    const TypeInfo *from;
    const TypeInfo *to;
    const TypeInfo *subfrom;
    const TypeInfo *subto;
    const TypeInfo *fromattr;
    const TypeInfo *toattr;
    int fromcv;
    int tocv;

    if (func_00115900(catch_type, throw_type))
        return objptr;
    new_objptr = 0;
    CAST_TYPE(user, throw_type, func_00115D80);
    if (user) {
        new_objptr = user->vtable->dcast.fn((char *)user + user->vtable->dcast.delta, catch_type, 1, objptr, 0, 0);
        goto done;
    }
    CAST_TYPE(from, throw_type, func_00119418);
    if (from == 0)
        goto done;
    CAST_TYPE(to, catch_type, func_00119418);
    if (to == 0)
        goto done;
    subfrom = from->type;
    subto = to->type;
    CAST_TYPE(fromattr, subfrom, func_001193A8);
    if (fromattr) {
        fromcv = fromattr->cv;
        subfrom = fromattr->type;
    } else {
        fromcv = 0;
    }
    CAST_TYPE(toattr, subto, func_001193A8);
    if (toattr) {
        tocv = toattr->cv;
        subto = toattr->type;
    } else {
        tocv = 0;
    }
    if ((fromcv & TYPE_CONST) > (tocv & TYPE_CONST) || (fromcv & TYPE_VOLATILE) > (tocv & TYPE_VOLATILE))
        goto done;
    if (func_00115900(subto, subfrom)) {
        new_objptr = objptr;
    } else if (func_00115900(subto, func_00118DC0())
               && (subfrom == 0 || DYNAMIC_CAST(subfrom, func_001192C8) == 0)) {
        new_objptr = objptr;
    } else {
        const TypeInfo *subuser;
        const TypeInfo *pfrom;
        const TypeInfo *pto;
        int constp;
        int writable;

        CAST_TYPE(subuser, subfrom, func_00115D80);
        if (subuser) {
            new_objptr = subuser->vtable->dcast.fn((char *)subuser + subuser->vtable->dcast.delta, subto, 1, objptr,
                                                   0, 0);
            goto done;
        }
        CAST_TYPE(pfrom, subfrom, func_00119418);
        if (pfrom == 0)
            goto done;
        CAST_TYPE(pto, subto, func_00119418);
        if (pto == 0)
            goto done;
        /* Pointers to pointers: compare level by level; a qualifier may only be added below const levels. */
        constp = tocv & TYPE_CONST;
        for (subto = pto->type, subfrom = pfrom->type;; subto = pto->type, subfrom = pfrom->type) {
            CAST_TYPE(fromattr, subfrom, func_001193A8);
            if (fromattr) {
                fromcv = fromattr->cv;
                subfrom = fromattr->type;
            } else {
                fromcv = 0;
            }
            CAST_TYPE(toattr, subto, func_001193A8);
            if (toattr) {
                tocv = toattr->cv;
                subto = toattr->type;
            } else {
                tocv = 0;
            }
            if ((fromcv & TYPE_CONST) > (tocv & TYPE_CONST)
                || (fromcv & TYPE_VOLATILE) > (tocv & TYPE_VOLATILE))
                goto done;
            if (!constp
                && ((fromcv & TYPE_CONST) < (tocv & TYPE_CONST)
                    || (fromcv & TYPE_VOLATILE) < (tocv & TYPE_VOLATILE)))
                goto done;
            if (func_00115900(subto, subfrom)) {
                new_objptr = objptr;
                break;
            }
            CAST_TYPE(pto, subto, func_00119418);
            CAST_TYPE(pfrom, subfrom, func_00119418);
            if (pto == 0 || pfrom == 0)
                goto done;
            writable = (tocv & TYPE_CONST) == 0;
            if (writable)
                constp = 0;
        }
    }
done:
    return new_objptr;
}
