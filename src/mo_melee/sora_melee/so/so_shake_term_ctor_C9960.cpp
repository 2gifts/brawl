#include <so/so_enable.h>
#include <types.h>

// Stand-in for soShakeTerm with the base its type information lists (soEnable): the constructor passes the active
// flag to the base. See so_shake_module_impl.h for the full class.
class soShakeTerm : public soEnable {
public:
    const void* m_data;
    int m_frame;
    u8 m_step;
    bool m_flag;
    float m_offset[2];

    soShakeTerm();
    virtual ~soShakeTerm();
};

soShakeTerm::soShakeTerm() : soEnable(false), m_data(NULL) { }
