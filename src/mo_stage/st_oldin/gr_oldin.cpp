#include <st_oldin/st_oldin.h>
#include <types.h>

grOldin* grOldin::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grOldin* ground = new (Heaps::StageInstance) grOldin(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(7);
    }
    return ground;
}

grOldin::~grOldin() {
}
