#ifndef GAME_H
#define GAME_H

//classes
#include "bn_regular_bg_ptr.h"

#include "player.h"
#include "enemy.h"
#include "projectile.h"
#include "hud.h"
#include "room.h"
#include "level.h"
#include "obstacle.h"
#include "level_generator.h"

//utilities and structures
#include "bn_optional.h"
#include "bn_vector.h"
#include "bn_random.h"
//txt
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_font.h"
#include "title_screen.h"
#include "save_data_struct.h"
#include "dialogue.h"

class Game {
public:
    Game();
    void update();
private:
    SRAMSaveData _save_data;

    enum class State {
        Title,
        Pause,
        Playing,
        GameOver
    };
    State _state;

    bn::sprite_font _font_sprite;
    bn::sprite_text_generator _text_generator;
    bn::vector<bn::sprite_ptr,20> _text_sprites;


    bn::random _rnd;
    bn::optional<Level> _level;
    Level_generator _level_generator;

    //interface management
    bn::optional<Hud> _hud;

    //entity management
    bn::optional<Player> _player;
    bn::vector<Item, 6> _pocket;
    int _selected_pocket_item;


    bn::vector<Enemy, max_enemies> _enemies;
    bn::vector<Obstacle, max_obstacles> _obstacles;
    bn::vector<Projectile, max_projectiles> _projectiles;

    int _bounds[4];
    int _frame;
    void game_over();
    void update_title();
    void update_pause();
    void update_playing();
    void update_game_over();

    bn::optional<bn::sprite_ptr> _spr_its_over;
    bn::optional<bn::regular_bg_ptr> _bg_fallen_sunset;

    bn::optional<TitleScreen> _title_screen;
    bn::optional<Dialogue> _dialogue;
};

#endif
