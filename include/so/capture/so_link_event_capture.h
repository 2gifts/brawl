#pragma once

#include <so/link/so_link_event_presenter.h>

// HYPOTHESIS: the link event (kind 8) soCaptureModuleImpl::capture sends to its new parent. The parent's catch side
// answers through it: it sets the base flag when it accepts, and fills the catch node, the motion offset and whether
// the capture is constrained (the capture module copies them to 0x14, 0x24 and 0x2D). Field names are guesses.
struct soLinkEventCapture : public soLinkEventArgs {
    int m_catchNode;    // 0x08
    int m_status;       // 0x0C
    float m_offsetX;    // 0x10
    float m_offsetY;    // 0x14
    int m_motionOffset; // 0x18
    bool m_constraint;  // 0x1C
    soLinkEventCapture(int status) :
        soLinkEventArgs(8), m_catchNode(-1), m_status(status), m_offsetX(0.0f), m_offsetY(0.0f), m_motionOffset(0),
        m_constraint(true) { }
};
