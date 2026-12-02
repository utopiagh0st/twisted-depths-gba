#ifndef BN_SPRITE_ITEMS_FULLBODY_PORTRAIT_FRAN_H
#define BN_SPRITE_ITEMS_FULLBODY_PORTRAIT_FRAN_H

#include "bn_sprite_item.h"

//{{BLOCK(fullbody_portrait_fran_bn_gfx)

//======================================================================
//
//	fullbody_portrait_fran_bn_gfx, 64x128@4, 
//	+ palette 16 entries, not compressed
//	+ 128 tiles Metatiled by 8x8 not compressed
//	Total size: 32 + 4096 = 4128
//
//	Time-stamp: 2026-11-26, 22:56:50
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_FULLBODY_PORTRAIT_FRAN_BN_GFX_H
#define GRIT_FULLBODY_PORTRAIT_FRAN_BN_GFX_H

#define fullbody_portrait_fran_bn_gfxTilesLen 4096
extern const bn::tile fullbody_portrait_fran_bn_gfxTiles[128];

#define fullbody_portrait_fran_bn_gfxPalLen 32
extern const bn::color fullbody_portrait_fran_bn_gfxPal[16];

#endif // GRIT_FULLBODY_PORTRAIT_FRAN_BN_GFX_H

//}}BLOCK(fullbody_portrait_fran_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item fullbody_portrait_fran(sprite_shape_size(sprite_shape::SQUARE, sprite_size::HUGE), 
            sprite_tiles_item(span<const tile>(fullbody_portrait_fran_bn_gfxTiles, 128), bpp_mode::BPP_4, compression_type::NONE, 2), 
            sprite_palette_item(span<const color>(fullbody_portrait_fran_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

