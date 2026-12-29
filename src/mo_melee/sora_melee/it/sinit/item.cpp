#define IT_MANAGER_IMPL // the customizer constructors and the guarded static object
#define IT_GEN_SHEET_KIND_INLINE_CTOR // the two sheet kinds are set directly by the initializer
#define IT_CUSTOMIZER_BOOL_HOOKS // as in it_item.cpp, see it/item.h
#include <it/it_gen_archive.h>
#include <it/it_status_uniq_process.h>
#include <it/item.h>
#include <types.h>

// MATCH-ONLY: the shared BSS base is 16 unidentified bytes before the two sheet kinds.
u32 lbl_27_bss_63C8[4];
itGenSheetKind lbl_27_bss_63D8(static_cast<Stages::srStageKind>(0xFF), 0);
itGenSheetKind lbl_27_bss_63E0(static_cast<Stages::srStageKind>(0xFF), 1);
itStatusUniqProcessHave lbl_27_bss_63F4;
itStatusUniqProcessStandby lbl_27_bss_6404;
itGroundConditionCheckerImpl lbl_27_bss_6414;

template <typename T> T itCustomizer<T>::unk0;
template itNullCustomizer itCustomizer<itNullCustomizer>::unk0;

// MATCH-ONLY: 12 unidentified bytes separate the last registration record from the weak
// customizer at 0x6430. Its guard at 0x643C is also tested by it_manager's initializer.
u32 lbl_27_bss_6424[3];
