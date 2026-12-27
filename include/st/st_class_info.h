#pragma once

// Local BrawlHeaders shadow: stClassInfo declares the two functions that every stage overrides (its vtable has empty slots for them).

#include <StaticAssert.h>
#include <gm/gm_lib.h>
#include <types.h>

class Stage;

class stClassInfo {
public:
    static stClassInfo* getClassInfo(Stages::srStageKind kind);
    // HYPOTHESIS: a member although it does not read this (the native code takes this in r3).
    void setClassInfo(Stages::srStageKind kind, stClassInfo* info);
    stClassInfo();
    virtual ~stClassInfo();
    virtual Stage* create() = 0;
    virtual void preload() = 0;
};

template <Stages::srStageKind I, class T>
class stClassInfoImpl : public stClassInfo {
private:
public:
    stClassInfoImpl() : stClassInfo() { setClassInfo(I, this); };
    virtual ~stClassInfoImpl();
    virtual T* create();
    virtual void preload();
};

#define ST_CLASS_INFO                              \
    template <Stages::srStageKind I, typename T>   \
    T* stClassInfoImpl<I, T>::create()             \
    {                                              \
        T* stage = new (Heaps::StageInstance) T(); \
        return stage;                              \
    };                                             \
    template <Stages::srStageKind I, typename T>   \
    stClassInfoImpl<I, T>::~stClassInfoImpl()      \
    {                                              \
        setClassInfo(I, 0);                        \
    }                                              \
    template <Stages::srStageKind I, typename T>   \
    void stClassInfoImpl<I, T>::preload()          \
    {                                              \
        return;                                    \
    }
