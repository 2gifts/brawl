#include <types.h>
#include <GameSpy/qr2/qr2regkeys.h>

// Function body derived from https://github.com/jj-link/brawl; it follows the
// GameSpy SDK's qr2regkeys.c.

// TODO: clean up, give variables real names
void fn_8037B354(int keyid, const char* key) {
    if (keyid < NUM_RESERVED_KEYS || keyid > MAX_REGISTERED_KEYS) {
        return;
    }
    qr2_registered_key_list[keyid] = key;
}
