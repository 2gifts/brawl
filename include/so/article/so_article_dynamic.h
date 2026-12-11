#pragma once

#include <so/article/so_article.h>
#include <so/article/so_article_mediator.h>
#include <so/so_array.h>
#include <types.h>

// HYPOTHESIS: one generated batch of articles (a wnClassInfoImpl-style pool unit): an id plus up to 20 article slots (0x60 bytes: the
// addUnit stack frame, the soArrayVector<soArticle*, 20> weak copies after this unit and ft_kirby_copy_ability_module.h).
class soArticleDynamicUnit {
    s32 m_id;
    soArrayVector<soArticle*, 20> m_articles;

public:
    soArticleDynamicUnit(s32 id) __attribute__((never_inline));
    soArticleDynamicUnit() __attribute__((never_inline));
    ~soArticleDynamicUnit() __attribute__((never_inline));
    soArray<soArticle*>& getArticleArray() __attribute__((never_inline));
    s32 getId() __attribute__((never_inline));
    void addArticle(soArticle* article) __attribute__((never_inline));
    void deactivate() __attribute__((never_inline));
    void dispose() __attribute__((never_inline));
    soArticle* getFreeArticle(u32 recycle) __attribute__((never_inline));
};

// HYPOTHESIS: the id-tagged group of units that one article kind owns.
class soArticleDynamicGroup {
    s32 m_id;
    soArrayVectorAbstract<soArticleDynamicUnit>* m_units;

    soArticleDynamicUnit* findUnit(s32 id) {
        if (m_units == 0) {
            return 0;
        }
        s32 num = m_units->size();
        for (s32 i = 0; i < num; i++) {
            if (id == m_units->at(i).getId()) {
                return &m_units->at(i);
            }
        }
        return 0;
    }

public:
    ~soArticleDynamicGroup();
    soArticleDynamicGroup();
    bool hasUnit(s32 id);
    void addUnit(s32 id, soArray<soArticle*>* articles);
    void deactivate();
    void dispose();
    soArray<soArticle*>& getArticleArray(s32 id);
    soArticle* getFreeArticle(s32 id, u32 recycle);
    s32 getId();
    void setId(s32 id);
    void setUnitList(soArrayVectorAbstract<soArticleDynamicUnit>* units);
};

// HYPOTHESIS: the callback object the dynamic mediator hands a freshly picked article to (slot 0); both transactors
// share this shape.
class soArticleTransactor {
public:
    virtual bool operate(soArticle* article, soModuleAccesser* acc) = 0;
};

// HYPOTHESIS: the mediator over soArticleDynamicGroup lists that hands out pooled articles (wnClassInfoImpl users).
class soArticleDynamicMediator : public soArticleMediator {
    soArticleDynamicGroup* m_current;
    soArrayVectorAbstract<soArticleDynamicGroup>* m_groups;
    soArticleTransactor* m_activateTransactor;
    soArticleTransactor* m_operateTransactor;
    bool m_autoRecycle;

    soArticleDynamicGroup* findGroup(s32 groupId) {
        s32 num = m_groups->size();
        for (s32 i = 0; i < num; i++) {
            if (groupId == m_groups->at(i).getId()) {
                return &m_groups->at(i);
            }
        }
        return 0;
    }

    soArticleDynamicGroup* findFreeGroup() {
        s32 num = m_groups->size();
        for (s32 i = 0; i < num; i++) {
            if (m_groups->at(i).getId() < 0) {
                return &m_groups->at(i);
            }
        }
        return 0;
    }

public:
    soArticleDynamicMediator(soArrayVectorAbstract<soArticleDynamicGroup>* groups);
    virtual ~soArticleDynamicMediator();
    void entryRange(s32 groupId, s32 unitId, soArray<soArticle*>* articles);
    void disposeGroup(s32 groupId);
    soArray<soArticle*>& getArticleArray(s32 groupId, s32 unitId);
    bool hasGroup(s32 groupId);
    void setCurrentGroup(s32 groupId);
    s32 getArrayNum();
    s32 getGroupId(s32 index);
    virtual void deactivate();
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    void setActivateTransactor(soArticleTransactor* transactor);
    void setOperateTransactor(soArticleTransactor* transactor);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
