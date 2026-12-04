#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <sq/sq_net_friend_list.h>
#include <sr/sr_common.h>
#include <types.h>

sqNetFriendList* sqNetFriendList::create() {
    return new (Heaps::GlobalMode) sqNetFriendList("sqNetFriendList");
}

void sqNetFriendList::start() {
    s32 kind = gfSceneManager::getInstance()->unk31C;
    unk14 = kind;
    unk8 = 0;
    unkC = g_gfApplication->unk110[0] != 0;
    switch (kind) {
    case 0x18:
    default:
        unk10 = 0;
        break;
    case 0x19:
        unk10 = 1;
        break;
    case 0x1a:
        unk10 = 2;
        break;
    case 0x1b:
        unk10 = 3;
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_378CC {

extern "C" {
extern char* g_GameGlobal;
extern char* g_gfApplication;
void OSReport(const char*, ...);
void fn_1_3D450();
void* searchScene__14gfSceneManagerFPCc(gfSceneManager*, const char*);
}

} // namespace jj_378CC

using namespace jj_378CC;

// The sequence of the online friend list: opens the friend list scene, then branches by the end code into the melee, kumite
// or homerun sequences or back to the main menu.
void sqNetFriendList::setNext() {
    int again;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    again = 1;

    while (again) {
        again = 0;
        switch (unk8) {
        default:
            mgr->setNextScene("scNetFriendList", unk10);
            unk8 = 1;
            break;
        case 1: {
            int seq = *(int*)((char*)mgr + 0x284);
            switch (seq) {
            default:
            case 3:
            case 6:
                unk8 = 2;
                break;
            case 7:
                unk8 = 8;
                break;
            case 0:
            case 1:
            case 2:
            case 4:
            case 5: {
                char* s = (char*)searchScene__14gfSceneManagerFPCc(mgr, "scNetFriendList");
                *(int*)(*(char**)(jj_378CC::g_GameGlobal + 0x1c) + 0x24) = *(int*)(s + 0x3A8);
                switch (seq) {
                case 0:
                    OSReport("EndCode: ENTRY_MELEE      \n");
                    unk8 = 3;
                    break;
                case 1:
                    OSReport("EndCode: ENTRY_BATTLE100  \n");
                    unk8 = 4;
                    break;
                case 2:
                    OSReport("EndCode: ENTRY_HOMERUN    \n");
                    unk8 = 5;
                    break;
                case 4:
                    OSReport("EndCode: WAIT_MELEE       \n");
                    unk8 = 6;
                    break;
                case 5:
                    OSReport("EndCode: WAIT_HOMERUN     \n");
                    unk8 = 7;
                    break;
                }
                break;
            }
            }
            again = 1;
            break;
        }
        case 2: {
            int r0 = unk14;
            int a;
            switch (r0) {
            default:
            case 0x18: a = 0x17; break;
            case 0x19: a = 0x18; break;
            case 0x1A: a = 0x19; break;
            case 0x1B: a = 0x1A; break;
            }
            mgr->setNextSequence("sqMenuMain", a);
            break;
        }
        case 3:
        case 6: {
            int a = 0;
            switch (unk8) {
            case 3: a = 0; break;
            case 6: a = 1; break;
            }
            mgr->setNextSequence("sqNetFriendMelee", a);
            break;
        }
        case 4:
            mgr->setNextSequence("sqNetFriendKumite", 0);
            break;
        case 5:
        case 7: {
            int a = 0;
            switch (unk8) {
            case 5: a = 0; break;
            case 7: a = 1; break;
            }
            mgr->setNextSequence("sqNetFriendHomerun", a);
            break;
        }
        case 8:
            fn_1_3D450();
            mgr->setNextSequence("sqMenuMain", 0x23);
            *(unsigned char*)(jj_378CC::g_gfApplication + 0x110) = unkC;
            break;
        }
    }
}

void sqNetFriendList::exit() { }
