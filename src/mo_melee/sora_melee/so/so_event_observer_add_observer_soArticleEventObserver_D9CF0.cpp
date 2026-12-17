#pragma force_active off
#define SO_ARTICLE_EVENT_OBSERVER_FULL // BYTES: the full class (its base vtable is the one soArticleEventObserver's destructor stores)
#include <so/article/so_article.h>
#include <new>

// MATCH-ONLY: constructing the base observer forces its vtable and addObserver into this unit.
#pragma dont_inline on
void vela_use(void* p) { new (p) soEventObserver<soArticleEventObserver>(0); }
#pragma dont_inline reset
