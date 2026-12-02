#define SO_TEMPLATE_WEAK_775AC
#define SO_NULLABLE_INTERFACE_BASE
#include <em/term/em_general_term_decide_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/article/so_article.h>
#include <so/transition/so_transition_module_impl.h>
#include <types.h>

int soTransitionTerm::checkEstablish(soModuleAccesser* accesserIn, u32* returnWord, void* generalTermCache) {
    soGeneralTermDecideModule* module =
        static_cast<soGeneralTermDecideModule*>(accesserIn->m_enumerationStart->m_generalTermDecideModule);
    s16 idx = m_generalTermIndex;
    while (idx >= 0) {
        u32 word = 0;
        if (!module->checkEstablish(&g_soGeneralTermManager.m_generalTerms[idx], accesserIn, &word,
                                    static_cast<soGeneralTermCache*>(generalTermCache))) {
            return 0;
        }
        *returnWord |= word;
        idx = g_soGeneralTermManager.m_indices[idx];
    }
    return 1;
}

bool soArticle::isConstraint(bool) {
    return false;
}

soGeneralTermDisideModuleImpl::~soGeneralTermDisideModuleImpl() { }

acCmdArgTermData acCmdArg::getTermData() const {
    if (m_isNull == 1)
        return acCmdArgTermData(-1);
    return acCmdArgTermData(m_dataPtr->data);
}

acCmdArg soGeneralTerm::getArg(int index) const {
    return acCmdArg(&m_animCmdTable.at(index + 1));
}

soArrayContractibleTable<acCmdArgConv> soGeneralTerm::getArgList() const {
    soArrayContractibleTable<acCmdArgConv> list(m_animCmdTable);
    acShiftCmdArg(list);
    return list;
}

acCmdArgTermData soGeneralTerm::getTermData() const {
    return getArg(-1).getTermData();
}

soGeneralTerm::soGeneralTerm(const soGeneralTerm& other) {
    if (other.getArg(-1).getArgType() != 6)
        return;
    *this = other;
}

bool soGeneralTermDisideModuleImpl::checkEstablish(soGeneralTerm* term, soModuleAccesser* moduleAccesser, u32* returnWord,
                                                   soGeneralTermCache* cache) {
    acCmdArgTermData data = term->getTermData();
    int termId = data.m_word & 0x7FFFFFFF;
    bool result;
    if (termId <= 9999)
        result = soGeneralTermDisideModuleImpl::checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
    else
        result = checkEstablishSub(termId, term, moduleAccesser, returnWord, cache);
    if (data.m_word & 0x80000000)
        return !result;
    return result;
}
