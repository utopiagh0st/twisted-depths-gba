#ifndef DIALOGUE_H
#define DIALOGUE_H

#include "bn_vector.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_font.h"
#include "bn_sprite_text_generator.h"
#include "bn_array.h"
#include "bn_string_view.h"

struct DialogueInfo {
    int speaker_name;
    bn::string_view text;
};

enum class Speakers {
    fay
    
};

class Dialogue {
public:
    Dialogue(int id);
private:
    void generate_text(bn::string_view text, int y_position);
    int _id;
    bn::string_view _current_text;
    bn::vector<bn::sprite_ptr, 3> _spr_dialogue_box;
    bn::vector<bn::sprite_ptr, 2> _spr_character_portrait;

    bn::sprite_font _font_sprite;
    bn::sprite_text_generator _text_generator;
    bn::vector<bn::sprite_ptr,20> _text_sprites;
};

constexpr int DIALOGUE_LOOKUP_SIZE = 1;
extern const bn::array<bn::string_view, DIALOGUE_LOOKUP_SIZE> DIALOGUE_LOOKUP;

#endif