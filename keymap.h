// WASD virtual-key -> arrow virtual-key. 0 = not a movement key.
// Shared by proxy.cpp (the DLL) and test.cpp (the self-check).
#pragma once
#ifndef VK_UP
  #define VK_LEFT  0x25
  #define VK_UP    0x26
  #define VK_RIGHT 0x27
  #define VK_DOWN  0x28
#endif

static inline unsigned short mapKey(unsigned int vk) {
    switch (vk) {
        case 'W': return VK_UP;
        case 'A': return VK_LEFT;
        case 'S': return VK_DOWN;
        case 'D': return VK_RIGHT;
        default:  return 0;
    }
}
