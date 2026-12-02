
@{{BLOCK(icon_press_a_bn_gfx)

@=======================================================================
@
@	icon_press_a_bn_gfx, 32x16@4, 
@	+ palette 16 entries, not compressed
@	+ 8 tiles Metatiled by 2x2 not compressed
@	Total size: 32 + 256 = 288
@
@	Time-stamp: 2026-11-27, 21:50:17
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global icon_press_a_bn_gfxTiles		@ 256 unsigned chars
	.hidden icon_press_a_bn_gfxTiles
icon_press_a_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x11111110,0x12333211,0x23111321,0x23131321
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x11111111,0x12222221,0x12333331
	.word 0x23111321,0x23131321,0x12333211,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x11313131,0x12333331,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x00000000,0x00000000,0x00000000,0x11111110,0x12333211,0x23111321,0x23131321,0x23111321
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000001,0x11111111,0x12222221,0x12333331
	.word 0x23131321,0x12333211,0x11111111,0x11111110,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x11313131,0x12333331,0x11111111,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global icon_press_a_bn_gfxPal		@ 32 unsigned chars
	.hidden icon_press_a_bn_gfxPal
icon_press_a_bn_gfxPal:
	.hword 0x7C1F,0x1000,0x3680,0x37A9,0x0000,0x0000,0x0000,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(icon_press_a_bn_gfx)
