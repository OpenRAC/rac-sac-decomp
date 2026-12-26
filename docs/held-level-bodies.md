# Matching bodies held back, and published sources with a redundant operation

Nothing is held back any more. This page used to list the functions with a C
source that links exactly at every placement but needs a form that the project
did not accept at the time. The last eleven of them, seven level functions and
four boot functions, were published after the decisions of 2026-12-26.

The decisions of the maintainer, each with conditions in `AGENTS.md`:

- 2026-12-22: a redundant operation that the retail code itself performs.
- 2026-12-24: an empty loop that the retail code itself performs.
- 2026-12-25: a read or a copy of a value that the retail code itself leaves
  unset.
- 2026-12-26: four forms that leave only a trace in the retail code, and a few
  forms that are each accepted for one source only.
  [inferred-forms.md](inferred-forms.md) lists every function that uses one.
- 2026-12-26: the statements with ordinary instructions in a closed group of
  library routines. [system-blocks.md](system-blocks.md) lists them.

A function that needs yet another form belongs on this page until the
maintainer has decided about it.

## Published sources with a similar form

These proved sources keep a redundant operation, because the retail code
performs it. The list holds the clear cases from the review notes and is not
complete. In addition, many sources store a base virtual table and
then the derived one, as inlined C++ constructors do. The maintainer accepted
the form on 2026-12-22, under the conditions given in `AGENTS.md`.

Many vector sources build a result in a temporary on the stack that nothing
reads again, or copy the fourth component of a vector without setting it. The
retail code has these stores and copies; they come from the operators of the
engine's vector classes, which return their result by value.

| Form | Sources |
| --- | --- |
| A value or result that is never read | `ClankSnowboard_Moved__FP4Moby`, `EnemyVan_Moved__FP4Moby`, `LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv`, `ANIM_ApplyManipulators__FP10ANIM_Mixerb`, `ExpatGuard_TypePreDrawBegin__FPC8MobyType`, `GCSMAXI_Init__Fv`, `sceScfGetLanguage`, `func_L02_00DB68` |
| A store or loop without effect | `DamIntro_Update__FP4Mobyf`, `VOTrigger_Update__FP4Mobyf`, `PlayAnimBlend__17ApeAnimCompositorUi…` (2 versions), `ArenaLizardThug_KickoffMoby__FP4MobyN20Pv`, `Reset__Q23IFF7CReader`, `WEAPON_Init__FP6PLAYER` |
| A redundant or repeated test | `Lvl02StartCam_Update__FP4Mobyf`, `Lvl04StartCam_Update__FP4Mobyf`, `GasTrapController_Update__FP4Mobyf`, `SCRNVENDOR_ProcessPurchase__Fv`, `EnemyCar_UpdateNormal__FP4MobyT0PC4VEC3i`, `EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i`, `func_L01_138130`, `BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe`, `BOLTCRANK_GetDirection__FP7RATCHET` |
| An empty branch | `PlasmaWhip_Update__FP4Mobyf` |
| Two branches or cases with the same body | `UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi_…` (12 versions), `OmniKeyController_Input__FP4Moby`, `SuckCannonCometShared_Update__FP4Mobyf`, `Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType` |
