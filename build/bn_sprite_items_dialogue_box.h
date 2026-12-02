#ifndef BN_SPRITE_ITEMS_DIALOGUE_BOX_H
#define BN_SPRITE_ITEMS_DIALOGUE_BOX_H

#include "bn_sprite_item.h"

//{{BLOCK(dialogue_box_bn_gfx)

//======================================================================
//
//	dialogue_box_bn_gfx, 192x64@4, 
//	+ palette 16 entries, not compressed
//	+ 192 tiles Metatiled by 8x8 not compressed
//	Total size: 32 + 6144 = 6176
//
//	Time-stamp: 2026-11-26, 22:56:50
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_DIALOGUE_BOX_BN_GFX_H
#define GRIT_DIALOGUE_BOX_BN_GFX_H

#define dialogue_box_bn_gfxTilesLen 6144
extern const bn::tile dialogue_box_bn_gfxTiles[192];

#define dialogue_box_bn_gfxPalLen 32
extern const bn::color dialogue_box_bn_gfxPal[16];

#endif // GRIT_DIALOGUE_BOX_BN_GFX_H

//}}BLOCK(dialogue_box_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item dialogue_box(sprite_shape_size(sprite_shape::SQUARE, sprite_size::HUGE), 
            sprite_tiles_item(span<const tile>(dialogue_box_bn_gfxTiles, 192), bpp_mode::BPP_4, compression_type::NONE, 3), 
            sprite_palette_item(span<const color>(dialogue_box_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

