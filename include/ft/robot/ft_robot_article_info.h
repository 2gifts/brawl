#pragma once

#include <ft/ft_common_data_accesser.h>
#include <types.h>
#include <wn/wn_article_build_info.h>

// Construction descriptors inferred from the article holder call sites.
struct ftRobotArticleKindInfo : wnArticleKindInfo {
    ftRobotArticleKindInfo() {
        kind = 0;
        subKind = Fighter_Robot;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the Beam data lookup reads the kind through a call)
};
// What the article constructors take (the same build data as wnArticleBuildInfo).
struct ftRobotArticleConstructionInfo : wnArticleBuildInfo { };
// HYPOTHESIS: the descriptor keeps the address of its by-value kind argument (the copy lives in the frame of the caller).
struct ftRobotArticleBuildInfo : ftRobotArticleConstructionInfo {
    ftRobotArticleBuildInfo(ftRobotArticleKindInfo kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};
// The holders keep the kind record by reference (see FT_ROBOT_ARTICLE_HOLDER in ft_robot.cpp).
struct ftRobotArticleBuildInfoRef : ftRobotArticleConstructionInfo {
    ftRobotArticleBuildInfoRef(const ftRobotArticleKindInfo& kind, soHeapModule* heap) {
        kindInfo = &kind;
        heapModule = heap;
    }
};
