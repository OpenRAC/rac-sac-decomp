struct ApeLightSet;
extern void _$_11ApeLightSet(struct ApeLightSet *object, int flags);

void Release__11ApeLightSet(struct ApeLightSet *object)
{
    if (object != 0)
        _$_11ApeLightSet(object, 3);
}
