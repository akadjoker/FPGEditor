// raylib's own static lib already bundles a compiled stb_rect_pack.h
// (used internally by rtext.c for font atlas packing), so defining
// STB_RECT_PACK_IMPLEMENTATION again here would collide with those
// symbols at link time. Just need the declarations - the implementation
// comes from libraylib.a.
#include "stb_rect_pack.h"
