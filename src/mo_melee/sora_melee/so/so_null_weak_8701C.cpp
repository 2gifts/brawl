#pragma force_active off
#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
#include <so/null/so_event_manage_module_null.h>
#include <so/article/so_article_mediator_null.h>
#include <new>

// MATCH-ONLY: the Null methods are normally out of line in so_null.cpp; inline copies here make this unit emit the vtable thunks.
inline s16 soEventManageModuleNull::addUnit(soEventUnit*) { return -1; }
inline void soEventManageModuleNull::eraseUnit(u32) { }
inline bool soEventManageModuleNull::isNullUnit(u32) { return true; }
inline void soEventManageModuleNull::eraseObserver(u32, int) { }
inline u32 soEventManageModuleNull::getObserverCapacity(u32) { return 0; }
inline u32 soEventManageModuleNull::getObserverSize(u32) { return 0; }
inline bool soEventManageModuleNull::isExist(short) { return false; }
inline s16 soEventManageModuleNull::getManageId() { return -1; }
inline soEventUnit* soEventManageModuleNull::getEventUnit(short) { return 0; }

#pragma dont_inline on
void so8701C_use0(void* p) { new (p) soEventManageModuleNull(); }
void so8701C_use1(void* p) { new (p) soArticleMediatorNull(); }
#pragma dont_inline reset
