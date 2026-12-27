#pragma once

#include <ft/ft_common_data_accesser.h>
#include <types.h>
#include <wn/wn_article_build_info.h>

// Construction descriptors inferred from the article holder call sites.
struct ftRobotArticleKind : wnArticleKindInfo {
    ftRobotArticleKind() {
        kind = 0;
        subKind = Fighter_Robot;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the Beam data lookup reads the kind through a call)
};
// What the article constructors take (the same build data as wnArticleBuildInfo).
struct ftRobotArticleConstructionInfo : wnArticleBuildInfo { };
// HYPOTHESIS: the descriptor keeps the address of its by-value kind argument (the copy lives in the frame of the caller).
struct ftRobotArticleBuildInfo : ftRobotArticleConstructionInfo {
    ftRobotArticleBuildInfo(ftRobotArticleKind kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};
// The holders keep the kind record by reference (see FT_ROBOT_ARTICLE_HOLDER in ft_robot.cpp).
struct ftRobotArticleBuildInfoRef : ftRobotArticleConstructionInfo {
    ftRobotArticleBuildInfoRef(const ftRobotArticleKind& kind, soHeapModule* heap) {
        kindInfo = &kind;
        heapModule = heap;
    }
};

// Robot-specific declaration of the shared weapon-data lookup entry point.
// Its full SDK template type is not reconstructed yet.
class ftRobotArticleDataAccesser {
public:
    void* getBeamData(ftKind kind, bool* resourceGroup) const;
    void* getFinalBeamData(ftKind kind, bool* resourceGroup) const;
    void* getGyroHolderData(ftKind kind, bool* resourceGroup) const;
    void* getGyroData(ftKind kind, bool* resourceGroup) const;
};
static_assert(sizeof(ftRobotArticleKind) == 8, "Article kind descriptor is wrong!");
static_assert(sizeof(ftRobotArticleConstructionInfo) == 8, "Article construction descriptor is wrong!");
