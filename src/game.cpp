//classes
#include "game.h"
#include "room_data.h"
#include "hud.h"
#include "player.h"
#include "enemy.h"
#include "projectile.h"
#include "obstacle.h"
#include <algorithm>
#include <string>

//utilities and structures
#include "bn_vector.h"
#include "bn_random.h"
//music and sounds
#include "bn_music.h"
#include "bn_music_items.h"
#include "bn_sound_items.h"
//input
#include "bn_keypad.h"
//sprites themselves
#include "bn_sprite_items_icon_player_head_fran.h"
#include "bn_sprite_items_icon_player_head_tobichu.h"
#include "bn_sprite_items_icon_small_up_arrow.h"
#include "bn_sprite_items_its_over.h"

#include "bn_regular_bg_items_bg_fallen_sunset.h"

//bgs
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_font.h"
#include "bn_sprite_items_common_fixed_8x8_font.h"
#include "bn_string.h"
#include "bn_string_view.h"

#include "bn_blending.h"
#include "bn_sram.h"
#include "save_data_struct.h"

Game::Game() :
    _state(State::Title),    //starts with title state
    _level_generator(_rnd),
    _font_sprite(bn::sprite_items::common_fixed_8x8_font),
    _text_generator(_font_sprite)
{   
    SRAMSaveData cart_sram_data;
    bn::sram::read(cart_sram_data);
    bn::array<char, 32> expected_format_tag;
    bn::istring_base expected_format_tag_istring(expected_format_tag._data);
    bn::ostringstream expected_format_tag_stream(expected_format_tag_istring);
    expected_format_tag_stream.append("SRAM check");
    if(cart_sram_data.format_tag != expected_format_tag) {
        cart_sram_data.format_tag = expected_format_tag;
        cart_sram_data.music_volume = 1;
        cart_sram_data.has_run_save = false;
        bn::sram::clear(bn::sram::size());
        bn::sram::write(_save_data);
    }
    _save_data = cart_sram_data;
    _frame = 0;
    _bounds[UP] = -60;   //up
    _bounds[DOWN] = 60;    //down
    _bounds[LEFT] = -80;   //left
    _bounds[RIGHT] = 80;    //right
    _selected_pocket_item = 0;
    _title_screen.emplace(_font_sprite, _text_generator, _save_data);
}

void Game::update_title() { //use this one as a template of a state change
    _title_screen->update();
    if (_title_screen->is_ready_to_start_new_game()) {  //game doesn't start till player presses start
        _player.emplace(_title_screen->get_selected_character(), bn::fixed_point(0,0), _rnd);   //replaces the empty player
        _title_screen.reset();
        _level.emplace(_level_generator.generate_level(LevelType::STREET));
        _level->load_room(_level->get_starting_room_pos(), _obstacles, _enemies);
        _hud.emplace(true);
        
        bn::music_items::moonsick_burg.play(_save_data.music_volume);    //banger starts
        
        _state = State::Playing;    //change of state
        bn::blending::set_transparency_alpha(bn::fixed(0.5));

        _pocket.push_back(Item(2, _rnd));
        _pocket.push_back(Item(0, _rnd));
        _pocket.push_back(Item(1, _rnd));
        _pocket.push_back(Item(1, _rnd));
        _pocket.push_back(Item(2, _rnd));
        _pocket.push_back(Item(2, _rnd));
    } else if (_title_screen->is_ready_to_continue_game()) {
        _player.emplace(_save_data.player_data, _rnd);   //replaces the empty player
        _title_screen.reset();
        _level.emplace(_save_data.level_data, _rnd);
        _level->load_room(_save_data.level_data.current_room_pos, _obstacles, _enemies);
        _hud.emplace(true);
        
        bn::music_items::popkorn.play(_save_data.music_volume);    //banger starts
        
        _state = State::Playing;    //change of state
        bn::blending::set_transparency_alpha(bn::fixed(0.5));

        _pocket.push_back(Item(2, _rnd));
        _pocket.push_back(Item(0, _rnd));
        _pocket.push_back(Item(1, _rnd));
        _pocket.push_back(Item(1, _rnd));
        _pocket.push_back(Item(2, _rnd));
        _pocket.push_back(Item(2, _rnd));
    }
}

void Game::update_pause() {
    if (bn::keypad::start_pressed()) {
        _level->toggle_map(false);
        bn::music::resume();
        _state = State::Playing;  //pause button just stops running the game logic
    } else if (bn::keypad::b_pressed()) {
        _state = State::Title;

        _save_data.has_run_save = true;
        _save_data.player_data = _player->get_player_data();
        _save_data.level_data = _level->get_level_data();
        
        bn::sram::write(_save_data);

        _projectiles.clear();
        _enemies.clear();
        _obstacles.clear();
        _pocket.clear();
        _player.reset();
        _level.reset();
        _hud.reset();
        _selected_pocket_item = 0;
        bn::music::stop();
        _title_screen.emplace(_font_sprite, _text_generator, _save_data);
    }
}

void Game::update_playing() {
    _level->update(_obstacles,_enemies);

    //Player
    _player->update(_obstacles, _projectiles, _enemies);    //cuz of bn::optional u gotta use the arrow -> to access an object's contents
    //Room Transition
    
    if (_player->get_position().y() < _bounds[UP]) {
        _player->set_position(bn::fixed_point(_player->get_position().x(),_bounds[DOWN] - 15));
        _player->set_freeze_movement(true);
        _level->begin_room_transition(UP, _obstacles, _enemies);
    } else if (_player->get_position().y() > _bounds[DOWN]) {
        _player->set_position(bn::fixed_point(_player->get_position().x(),_bounds[UP] + 10));
        _player->set_freeze_movement(true);
        _level->begin_room_transition(DOWN, _obstacles, _enemies);
    } else if (_player->get_position().x() < _bounds[LEFT]) {
        _player->set_position(bn::fixed_point(_bounds[RIGHT] - 10,_player->get_position().y()));
        _player->set_freeze_movement(true);
        _level->begin_room_transition(LEFT, _obstacles, _enemies);
    } else if (_player->get_position().x() > _bounds[RIGHT]) {
        _player->set_position(bn::fixed_point(_bounds[LEFT] + 10,_player->get_position().y()));
        _player->set_freeze_movement(true);
        _level->begin_room_transition(RIGHT, _obstacles, _enemies);
    }

    if (_level->can_unfreeze_movement() && !_level->is_doing_room_transition()) {
        _player->set_freeze_movement(false);
        _level->set_can_unfreeze_movement(false);
    }
    

    //Miscelaneous inputs
    if (bn::keypad::a_pressed() && _enemies.size() < max_enemies) {
        _enemies.push_back(Enemy(EnemyType::Plug, bn::fixed_point(_rnd.get_int(-66,66), _rnd.get_int(-50,48)), _rnd));
    }
    //&& _projectiles.size() < max_projectiles
    if (bn::keypad::b_held() && _projectiles.size() < max_projectiles) {
        _player->attack(_projectiles);
    }
    if (bn::keypad::start_pressed()) {
        bn::music::pause();
        if (_enemies.size() == 0) {
            _level->toggle_map(true);
        }
        _state = State::Pause;  //pause button just stops running the game logic
    }
    if (bn::keypad::l_pressed() && _pocket.size() > 0) {
        _pocket[_selected_pocket_item].do_item_effect(_player.value());
    }

    if (bn::keypad::r_pressed() && _pocket.size() > 0) {
        _selected_pocket_item++;
        if (_selected_pocket_item >= _pocket.size()) {
            _selected_pocket_item = 0;
        }
    }

    //Enemies
    for (Enemy& enemy : _enemies) {
        enemy.update(_bounds[UP], _bounds[DOWN], _bounds[LEFT], _bounds[RIGHT], _player->get_position(), _obstacles, _projectiles);
        // Colission checks
        if (!enemy.is_dying() && _player->get_hitbox().intersects(enemy.get_hitbox())) {
            if (_player->is_doing_burst_attack()) {
                enemy.take_damage(_player->get_damage());
                enemy.apply_knockback(_player->get_shot_velocity() * _player->get_attack_knockback());
            } else {
                _player->take_damage(1);
                _player->apply_knockback(enemy.get_velocity());
            }
        }
        for (Projectile& projectile : _projectiles) {
            if (enemy.get_hitbox().intersects(projectile.get_hitbox()) && projectile.get_owner() == ProjectileOwner::Player) {
                if (!enemy.is_dying() && !projectile.is_piercing()) {
                    projectile.set_alive(false);
                }
                enemy.take_damage(projectile.get_damage());
                enemy.apply_knockback(projectile.get_unit_velocity_vector() * projectile.get_knockback());
            } else if (_player->get_hitbox().intersects(projectile.get_hitbox()) && projectile.get_owner() == ProjectileOwner::Enemy) {
                if (!projectile.is_piercing()) {
                    projectile.set_alive(false);
                }
                _player->take_damage(projectile.get_damage().ceil_integer());
                _player->apply_knockback(projectile.get_unit_velocity_vector() * projectile.get_knockback());
            }   
            
        }
    }

    for (Projectile& projectile : _projectiles) {
        if (!projectile.is_spectral()) {
            for (Obstacle& obstacle : _obstacles) {
                if (projectile.get_hitbox().intersects(obstacle.get_hitbox_for_projectile())) {
                    projectile.set_alive(false);
                }
            }
        }
    }

    if (_frame % 5 == 0) { // DO every 5 frames
    for(int i = 0; i < _enemies.size(); ++i) {
        for(int j = i + 1; j < _enemies.size(); ++j) {
            Enemy& enemy1 = _enemies[i];
            Enemy& enemy2 = _enemies[j];

            if(enemy1.get_hitbox().intersects(enemy2.get_hitbox())) {
                bn::fixed_point direction =
                    enemy1.get_position() - enemy2.get_position();

                bn::fixed length = bn::sqrt(
                    direction.x() * direction.x() +
                    direction.y() * direction.y()
                );

                if(length != 0)
                {
                    direction.set_x(direction.x() / length);
                    direction.set_y(direction.y() / length);

                    enemy1.apply_knockback(direction * bn::fixed(0.2));
                    enemy2.apply_knockback(-direction * bn::fixed(0.2));
                }
            }
        }
    }
}

    //Projectiles
    for (Projectile& projectile : _projectiles) {
        projectile.update();
    }
    for (Obstacle& obstacle : _obstacles) {
        obstacle.update();
    }
    //enemies
    for(int i = 0; i < _enemies.size(); ) { //erasing dead guys
        if(!_enemies[i].is_alive()) {
            _enemies.erase(_enemies.begin() + i); //using pointers!!
        } else {
            ++i;
        }
    }

    for(int i = 0; i < _projectiles.size(); ) { //erasing stray shots
        if(!_projectiles[i].is_alive()) {
            _projectiles.erase(_projectiles.begin() + i); //using pointers!!
        } else {
            ++i;
        }
    }

    //HUD
    _hud->update(_player.value(), _pocket, _selected_pocket_item);
    if (_player->get_hp() <= 0) {
        game_over();
    }
}

void Game::game_over() {
    _state = State::GameOver;

    _save_data.has_run_save = false;
    bn::sram::write(_save_data);

    _projectiles.clear();
    _enemies.clear();
    _obstacles.clear();
    _pocket.clear();
    _player.reset();
    _level.reset();
    _hud.reset();
    _selected_pocket_item = 0;
    bn::music::stop();
    bn::music_items::lamour_toujours_remix.play(_save_data.music_volume);
    _bg_fallen_sunset.emplace(bn::regular_bg_items::bg_fallen_sunset.create_bg(0,0));
    _bg_fallen_sunset->set_priority(3);
    _text_generator.generate(-35,0, "it's over", _text_sprites);
    _spr_its_over.emplace(bn::sprite_items::its_over.create_sprite(-88,48));
}

void Game::update_game_over() {
    _bg_fallen_sunset->set_x(_bg_fallen_sunset->x() + 0.1);
    if (_bg_fallen_sunset->x() > 256) {
        _bg_fallen_sunset->set_x(1);
    }
    if (bn::keypad::start_pressed()) {
        _text_sprites.clear();
        _bg_fallen_sunset.reset();
        _spr_its_over.reset();
        bn::music::stop();
        _title_screen.emplace(_font_sprite, _text_generator, _save_data);
        _state = State::Title;
    }
}

void Game::update() {   //main update loop
    switch (_state) {   //switch to use different update thingys
        case State::Title:
            update_title();
            _rnd.update();
            break;
        case State::Playing:
            update_playing();
            break;
        case State::Pause:
            update_pause();
            break;
        case State::GameOver:
            update_game_over();
            break;
        default:
            break;
    }
    _frame++;
    if (_frame > 60) {
        _frame = 1;
    }
    
    _rnd.update();
}
