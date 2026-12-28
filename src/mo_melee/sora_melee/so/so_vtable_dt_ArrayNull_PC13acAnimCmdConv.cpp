#pragma force_active off
class acAnimCmdConv;
// MATCH-ONLY: stand-in whose first virtual is defined nowhere, so the vtable stays external.
template <class T>
class soArrayNull;
template <>
class soArrayNull<const acAnimCmdConv*> {
public:
    soArrayNull();
    virtual void unitKey();
    virtual ~soArrayNull();
};

soArrayNull<const acAnimCmdConv*>::~soArrayNull() { }
