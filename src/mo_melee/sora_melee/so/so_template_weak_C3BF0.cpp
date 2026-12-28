#define SO_ARRAY_VECTOR_NATIVE 1
#include <revolution/OS/OSError.h>
#include <so/article/so_article_dynamic.h>
#include <types.h>

soArticleDynamicGroup::~soArticleDynamicGroup() { }

soArticleDynamicGroup::soArticleDynamicGroup() : m_id(-1), m_units(0) { }

bool soArticleDynamicGroup::hasUnit(s32 id) {
    if (m_units == 0) {
        return false;
    }
    s32 num = m_units->size();
    for (s32 i = 0; i < num; i++) {
        if (id == m_units->at(i).getId()) {
            return true;
        }
    }
    return false;
}

void soArticleDynamicGroup::addUnit(s32 id, soArray<soArticle*>* articles) {
    if (m_units != 0) {
        soArticleDynamicUnit unit(id);
        for (s32 i = 0; i < articles->size(); i++) {
            unit.addArticle(articles->at(i));
        }
        m_units->push(unit);
    }
}

void soArticleDynamicGroup::deactivate() {
    if (m_units != 0) {
        s32 num = m_units->size();
        for (s32 i = 0; i < num; i++) {
            m_units->at(i).deactivate();
        }
    }
}

void soArticleDynamicGroup::dispose() {
    m_id = -1;
    if (m_units != 0) {
        s32 num = m_units->size();
        for (s32 i = 0; i < num; i++) {
            m_units->at(i).dispose();
        }
        m_units->clear();
    }
}

soArray<soArticle*>& soArticleDynamicGroup::getArticleArray(s32 id) {
    soArticleDynamicUnit* found = findUnit(id);
    if (found == 0) {
        return getNullArray<soArticle*>();
    }
    return found->getArticleArray();
}

soArticle* soArticleDynamicGroup::getFreeArticle(s32 id, u32 recycle) {
    soArticleDynamicUnit* found = findUnit(id);
    if (found == 0) {
        return 0;
    }
    return found->getFreeArticle(recycle);
}

s32 soArticleDynamicGroup::getId() {
    return m_id;
}

void soArticleDynamicGroup::setId(s32 id) {
    m_id = id;
}

void soArticleDynamicGroup::setUnitList(soArrayVectorAbstract<soArticleDynamicUnit>* units) {
    m_units = units;
}

soArticleDynamicUnit::soArticleDynamicUnit(s32 id) : m_id(id) { }

soArticleDynamicUnit::soArticleDynamicUnit() : m_id(-1) { }

soArticleDynamicUnit::~soArticleDynamicUnit() { }

soArray<soArticle*>& soArticleDynamicUnit::getArticleArray() {
    return m_articles;
}

s32 soArticleDynamicUnit::getId() {
    return m_id;
}

void soArticleDynamicUnit::addArticle(soArticle* article) {
    m_articles.push(article);
}

void soArticleDynamicUnit::deactivate() {
    s32 num = m_articles.size();
    for (s32 i = 0; i < num; i++) {
        soArticle* article = m_articles.at(i);
        if (article == 0) {
            OSReport("wnClassInfoImpl::deactivate instance is NULL\n");
        } else {
            article->setDeactivateDescendant();
        }
    }
}

void soArticleDynamicUnit::dispose() {
    m_articles.clear();
    m_id = -1;
}

soArticle* soArticleDynamicUnit::getFreeArticle(u32 recycle) {
    s32 num = m_articles.size();
    soArticle* oldest = 0;
    for (s32 i = 0; i < num; i++) {
        if (!m_articles.at(i)->isActiveArticle()) {
            return m_articles.at(i);
        }
        if (oldest != 0) {
            soArticle*& current = m_articles.at(i);
            float oldestFrame = oldest->getActiveGlobalFrame();
            if (!(current->getActiveGlobalFrame() < oldestFrame)) {
                continue;
            }
        }
        oldest = m_articles.at(i);
    }
    if (recycle == 1 && oldest != 0) {
        oldest->deactivateArticle();
        return oldest;
    }
    return 0;
}
