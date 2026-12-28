#pragma force_active off
class soStatusUniqProcess;
// MATCH-ONLY: stand-in whose first virtual is defined nowhere, so the vtable stays external.
template <class T>
class soArrayNull;
template <>
class soArrayNull<soStatusUniqProcess*> {
public:
    soArrayNull();
    virtual void unitKey();
    virtual ~soArrayNull();
};

soArrayNull<soStatusUniqProcess*>::soArrayNull() { }
