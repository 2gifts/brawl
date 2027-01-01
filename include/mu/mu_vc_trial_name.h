// Names that are put together at run time (nodes and animations), shared by the adventure menus.
#pragma once

#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// A name that is put together from a text and numbers; each step works on a copy.
template <int N>
struct muVCTrialName {
    char m_str[N];

    muVCTrialName() { m_str[0] = '\0'; }
    muVCTrialName(const char* const& str) {
        m_str[0] = '\0';
        strcat(m_str, str);
    }
    void append(const int& no) {
        char* end = m_str + strlen(m_str);
        sprintf(end, "%d", no);
    }
    void append(const s32& no) { sprintf(m_str + strlen(m_str), "%d", no); }
    // The name with the separator before the number of an animation.
    muVCTrialName separated() const {
        muVCTrialName name = *this;
        strcat(name.m_str, "__");
        return name;
    }
    // The name with a text appended.
    muVCTrialName operator+(const char* str) const {
        muVCTrialName name = *this;
        strcat(name.m_str, str);
        return name;
    }
    // The name with a number appended.
    friend muVCTrialName operator+(muVCTrialName name, const int& no) {
        name.append(no);
        return name;
    }
};

// The name of the model of an object (from the resource of the model), which the names of its animations start with.
static inline const char* getMdlName(MuObject* object) {
    const nw4r::g3d::ResMdlData& data = object->m_resMdl.ref();
    return data.m_toName != 0 ? (const char*)&data + data.m_toName : NULL;
}

// Each sets an animation of an object by its number: the name is the name of the model, the separator and the number.
static inline void setVisAnim(MuObject* object, int no) {
    object->changeVisAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setTexPatAnim(MuObject* object, int no) {
    object->changeTexPatAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setClrAnim(MuObject* object, int no) {
    object->changeClrAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setNodeAnim(MuObject* object, int no) {
    object->changeNodeAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
static inline void setTexSrtAnim(MuObject* object, int no) {
    object->changeTexSrtAnimNIf((muVCTrialName<65>(getMdlName(object)).separated() + no).m_str);
}
