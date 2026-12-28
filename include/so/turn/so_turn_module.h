#pragma once

// Turn-module vtable order verified against soTurnModuleImpl, its reflector caller and the emTurnModuleImpl vtable of
// sora_enemy (the slot names are the module map's, the accessors' bodies are the weak copies in the turn unit there).
struct soTurnData {
    const float* angles;
    unsigned int endFrame;
};

class soTurnModule {
public:
    virtual ~soTurnModule();
    virtual void activate() = 0;
    virtual void set(const soTurnData* data, bool changeLr, bool isExtern, float lr) = 0;
    virtual void end() = 0;
    virtual void update(bool active) = 0;
    // HYPOTHESIS: the reflector status asks whether a turn is already running before it starts another one.
    virtual bool isTurn() = 0;
    virtual bool isExtern() = 0;
    virtual float getRY() = 0;
    virtual float getRYLr() = 0;
    virtual unsigned int getEndFrame() = 0;
    virtual void setOmitIntermediate(bool omit) = 0;
};
