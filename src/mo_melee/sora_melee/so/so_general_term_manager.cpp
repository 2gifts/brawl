#define SO_GENERAL_TERM_MANAGER_IMPL
#include <memory.h>
#include <so/transition/so_transition_module_impl.h>
#include <types.h>

soGeneralTermManager g_soGeneralTermManager;

void soGeneralTermManager::initialize(int num, Heaps::HeapType heapType) {
    if (m_generalTerms2 != NULL || m_indices2 != NULL) {
        return;
    }
    m_generalTerms2 = new (heapType) soGeneralTerm[num];
    m_indices2 = new (heapType) s16[num];
    soGeneralTermPool& pool = *this;
    pool.set(m_generalTerms2, m_indices2, num);
}

soGeneralTerm::soGeneralTerm() { }

soGeneralTermManager::~soGeneralTermManager() { }
