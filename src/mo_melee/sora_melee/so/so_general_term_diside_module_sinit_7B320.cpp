// MATCH-ONLY: stand-ins whose first virtual is defined nowhere, so both vtables stay external.
class soNullable {
public:
    virtual bool isNull() const;
    bool m_isNull;
    soNullable(bool isNull) : m_isNull(isNull) { }
};

class soGeneralTermDisideModuleImpl : public soNullable {
public:
    soGeneralTermDisideModuleImpl() : soNullable(false) { }
    virtual ~soGeneralTermDisideModuleImpl();
};

soGeneralTermDisideModuleImpl lbl_27_bss_170;
