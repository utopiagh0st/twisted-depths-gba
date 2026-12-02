#ifndef BN_SPRITE_ITEMS_ICON_PRESS_A_H
#define BN_SPRITE_ITEMS_ICON_PRESS_A_H

#include "bn_sprite_item.h"

//{{BLOCK(icon_press_a_bn_gfx)

//======================================================================
//
//	icon_press_a_bn_gfx, 32x16@4, 
//	+ palette 16 entries, not compressed
//	+ 8 tiles Metatiled by 2x2 not compressed
//	Total size: 32 + 256 = 288
//
//	Time-stamp: 2026-11-27, 21:50:17
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_ICON_PRESS_A_BN_GFX_H
#define GRIT_ICON_PRESS_A_BN_GFX_H

#define icon_press_a_bn_gfxTilesLen 256
extern const bn::tile icon_press_a_bn_gfxTiles[8];

#define icon_press_a_bn_gfxPalLen 32
extern const bn::color icon_press_a_bn_gfxPal[16];

#endif // GRIT_ICON_PRESS_A_BN_GFX_H

//}}BLOCK(icon_press_a_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item icon_press_a(sprite_shape_size(sprite_shape::SQUARE, sprite_size::NORMAL), 
            sprite_tiles_item(span<const tile>(icon_press_a_bn_gfxTiles, 8), bpp_mode::BPP_4, compression_type::NONE, 2), 
            sprite_palette_item(span<const color>(icon_press_a_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

