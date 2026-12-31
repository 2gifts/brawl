#pragma once
#ifdef SO_INSTANCE_UNIT_LOCAL_TEMPLATE
// The sora_melee units that need the signed attribute copies use the local template copy instead.
#include <so/templates/so_instance_unit.h>
#else

#include <StaticAssert.h>
#include <types.h>
#include <type_traits>

typedef s16 soAttributeMask;
static const soAttributeMask ATTRIBUTE_MASK_NONE = 0;
struct soAttributeFlag {
    union {
        struct {
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
            bool : 1;
        };
        soAttributeMask m_mask;
    };
    soAttributeFlag() : m_mask(ATTRIBUTE_MASK_NONE) { }
    soAttributeFlag(soAttributeMask bits) : m_mask(bits) { }
#ifdef FT_ENTRY_OBSERVER_RECORDS
    // ft_entry owns the weak copies of its observer records: the copy reads the mask as a signed halfword.
    soAttributeFlag(const soAttributeFlag& other) : m_mask(other.m_mask) { }
    soAttributeFlag& operator=(const soAttributeFlag& other) {
        m_mask = other.m_mask;
        return *this;
    }
#endif
    ~soAttributeFlag() { }
};

template <class T>
class soInstanceUnit {
public:
    T m_element;
    int m_id;

#ifdef FT_ENTRY_OBSERVER_RECORDS
    // ft_entry's observer records: the default constructor leaves the element alone.
    soInstanceUnit() : m_id(-1) { }
#else
    soInstanceUnit() : m_element(), m_id(-1) { }
#endif
    soInstanceUnit(T& elm, s32 id) : m_element(elm), m_id(id) { }
    s32 getId() const { return m_id; }
#ifdef WN_EVENT_UNIT_DTOR_INLINE
    // The records have a destructor in the original (a weak function the array teardown names).
    ~soInstanceUnit() { }
#endif
};

template <typename T>
class soInstanceUnitFullProperty : public soInstanceUnit<T> {
public:
    soAttributeFlag m_attribute;
    s16 m_10;

    soInstanceUnitFullProperty() : m_attribute(0), m_10(-1) { }
    soInstanceUnitFullProperty(T& elm, s32 id, soAttributeFlag attr, s16 p4) :
#ifdef WN_EM_SIMPLE_PROPERTY_COPY
        soInstanceUnit<T>(elm, id), m_attribute(attr.m_mask), m_10(p4) { }
#else
        soInstanceUnit<T>(elm, id), m_attribute(attr), m_10(p4) { }
#endif
    ~soInstanceUnitFullProperty() { }

    soAttributeFlag getAttribute() const {
        return m_attribute;
    }
};

// TODO: inferred class
template <typename T>
class soInstanceUnitFullPropertyWrapper {
public:
    soAttributeFlag m_attr;
    soInstanceUnitFullProperty<T> m_prop;

    soInstanceUnitFullPropertyWrapper() { }
    soInstanceUnitFullPropertyWrapper(soAttributeFlag attr, T& elm, s32 id, s16 p4) :
        m_attr(attr), m_prop(elm, id, m_attr, p4) { }
    ~soInstanceUnitFullPropertyWrapper() { }
};
#endif // SO_INSTANCE_UNIT_LOCAL_TEMPLATE
