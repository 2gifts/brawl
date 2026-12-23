#pragma once

#include <so/so_null.h>

class soModuleAccesser;
struct soGimmickEventArgs;

// HYPOTHESIS: parameter block read by the term functions (stage gimmick area data)
struct ftAreaGimmickTermParam {
    u16 m_0;
    u16 m_2;
    int m_4;
    int m_8;
    int m_c;
    u16 m_10;
};

// HYPOTHESIS: second parameter block of the term functions
struct ftAreaGimmickTermParam2 {
    int m_0;
    int m_4;
    int m_8;
    u8 m_c;
    u8 m_d;
    s8 m_e;
    float m_10;
};

class ftAreaGimmickTerm : public soNullable {
public:
    ftAreaGimmickTerm(bool isNull) : soNullable(isNull) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) = 0;
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) = 0;

    // HYPOTHESIS: table of terms indexed by id
    static ftAreaGimmickTerm* getTerm(int index);
};

class ftAreaGimmickTermNull : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermNull() : ftAreaGimmickTerm(true) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual ~ftAreaGimmickTermNull();
};
