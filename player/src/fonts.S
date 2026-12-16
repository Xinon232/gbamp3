/* SuperFW font glyphs (GPL-3.0-or-later; UNSCII/Unifont sources), Latin, Greek,
 * Cyrillic, CJK, kana and Hangul. */
    .section .rodata.font_pack_main,"a"
    .align 2
    .global font_pack_main
font_pack_main:
    .incbin "fonts.pack"
