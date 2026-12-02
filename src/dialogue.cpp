#include "dialogue.h"
#include "bn_string_view.h"
#include "bn_sprite_items_common_fixed_8x8_font_nokia.h"
#include "bn_sprite_items_fullbody_portrait_fran.h"
#include "bn_sprite_items_dialogue_box.h"

Dialogue::Dialogue(int dialogue_id):
    _font_sprite(bn::sprite_items::common_fixed_8x8_font_nokia),
    _text_generator(_font_sprite)
{
    _spr_dialogue_box.push_back(bn::sprite_items::dialogue_box.create_sprite(-56,72,0));
    _spr_dialogue_box.push_back(bn::sprite_items::dialogue_box.create_sprite(0,72,1));
    _spr_dialogue_box.push_back(bn::sprite_items::dialogue_box.create_sprite(56,72,2));
    _spr_character_portrait.push_back(bn::sprite_items::fullbody_portrait_fran.create_sprite(-56,-46,0));
    _spr_character_portrait.push_back(bn::sprite_items::fullbody_portrait_fran.create_sprite(-56,18,1));

    _current_text = DIALOGUE_LOOKUP[dialogue_id];
    generate_text(_current_text, 52);
}

void Dialogue::generate_text(bn::string_view text, int y_position) {
    if(text.size() > 21) {
        int next_line_start;
        for(int i = 21; i > 0; i--) {
            if (text.at(i) == ' ') {
                next_line_start = i+1;
                break;
            }
        }
        _text_generator.generate(-85, y_position, text.substr(0,next_line_start-1), _text_sprites);
        generate_text(text.substr(next_line_start), y_position+10);
    } else {
        _text_generator.generate(-85, y_position, text, _text_sprites);
    }
}


const bn::array<bn::string_view, DIALOGUE_LOOKUP_SIZE> DIALOGUE_LOOKUP = {{
    "Fran: quisiera ser una mosca para pararme en tu piel" //0
}};