#ifndef BN_SPRITE_ITEMS_COMMON_FIXED_8X8_FONT_NOKIA_H
#define BN_SPRITE_ITEMS_COMMON_FIXED_8X8_FONT_NOKIA_H

#include "bn_sprite_item.h"

//{{BLOCK(common_fixed_8x8_font_nokia_bn_gfx)

//======================================================================
//
//	common_fixed_8x8_font_nokia_bn_gfx, 8x880@4, 
//	+ palette 16 entries, not compressed
//	+ 110 tiles not compressed
//	Total size: 32 + 3520 = 3552
//
//	Time-stamp: 2026-11-27, 23:00:22
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_COMMON_FIXED_8X8_FONT_NOKIA_BN_GFX_H
#define GRIT_COMMON_FIXED_8X8_FONT_NOKIA_BN_GFX_H

#define common_fixed_8x8_font_nokia_bn_gfxTilesLen 3520
extern const bn::tile common_fixed_8x8_font_nokia_bn_gfxTiles[110];

#define common_fixed_8x8_font_nokia_bn_gfxPalLen 32
extern const bn::color common_fixed_8x8_font_nokia_bn_gfxPal[16];

#endif // GRIT_COMMON_FIXED_8X8_FONT_NOKIA_BN_GFX_H

//}}BLOCK(common_fixed_8x8_font_nokia_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item common_fixed_8x8_font_nokia(sprite_shape_size(sprite_shape::SQUARE, sprite_size::SMALL), 
            sprite_tiles_item(span<const tile>(common_fixed_8x8_font_nokia_bn_gfxTiles, 110), bpp_mode::BPP_4, compression_type::NONE, 110), 
            sprite_palette_item(span<const color>(common_fixed_8x8_font_nokia_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

