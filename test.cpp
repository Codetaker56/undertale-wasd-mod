// Self-check for the WASD->arrow table. Fails the build if the mapping breaks.
#include <cassert>
#include <cstdio>
#include "keymap.h"

int main() {
    assert(mapKey('W') == VK_UP);
    assert(mapKey('A') == VK_LEFT);
    assert(mapKey('S') == VK_DOWN);
    assert(mapKey('D') == VK_RIGHT);
    assert(mapKey('Q') == 0);   // untouched key
    assert(mapKey('Z') == 0);
    printf("keymap ok\n");
    return 0;
}
