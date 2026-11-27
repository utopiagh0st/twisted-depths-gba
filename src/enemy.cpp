#include "enemy.h"
#include "obstacle.h"
#include "projectile.h"

#include "bn_vector.h"

#include "bn_fixed_point.h"
#include "bn_math.h"
#include "bn_rect.h"
#include "bn_sprite_animate_actions.h"
#include "bn_random.h"

#include "bn_sprite_items_enemy.h"
#include "bn_sprite_items_enemy_peppergum.h"
#include "bn_sprite_items_enemy_castabell.h"
#include "bn_sprite_items_enemy_plug.h"
#include "bn_sprite_items_visual_enemy_damage.h"


#include "bn_sprite_items_hitbox.h"


static bn::sprite_ptr create_character_sprite(EnemyType type, bn::fixed_point position) { //Character sprite selector
    switch(type) {
        case EnemyType::LimeCat:
            return bn::sprite_items::enemy.create_sprite(position);
        case EnemyType::PepperGum:
            return bn::sprite_items::enemy_peppergum.create_sprite(position);
        case EnemyType::Castabell:
            return bn::sprite_items::enemy_castabell.create_sprite(position);
        case EnemyType::Plug:
            return bn::sprite_items::enemy_plug.create_sprite(position);
    }

    return bn::sprite_items::enemy.create_sprite(position);
}

Enemy::Enemy(EnemyType type, bn::fixed_point position, bn::random& rnd) :
    _rnd(rnd),
    _sprite(create_character_sprite(type, position)),
    _damage_sprite(bn::sprite_items::visual_enemy_damage.create_sprite(position))
{
    _damage_sprite.set_visible(false);

    _dying = false;
    _debug = false;
    _alive = true;
    _position = position;
    _velocity = bn::fixed_point(0,0);
    _facing_direction = 1;
    
    _cooldown = 0;
    _step = 0;
    _knockback_velocity = bn::fixed_point(0,0);
    _i_frames = 0.1;
    _i_frames_counter = 0;
    //optional attributes
    _type = type;
    _sprite.set_bg_priority(2);
    _sprite.set_z_order(1);
    _hitbox_x_offset = -1;
    _hitbox_y_offset = 1;
    _hitbox_width = 8;
    _hitbox_height = 9;
    initial_setup();
    if (_debug) {
        _spr_hitbox.emplace(bn::sprite_items::hitbox.create_sprite(position));
    }
}

void Enemy::initial_setup() {
    switch(_type) {
    case EnemyType::PepperGum:
        _friction = bn::fixed(0.4);
        _acceleration = bn::fixed(0.3);
        _max_speed = bn::fixed(1.5);
        _hp = bn::fixed(5);
        _sprite_anim.emplace(
            bn::sprite_animate_action<3>::forever(
                _sprite,
                5,
                bn::sprite_items::enemy_peppergum.tiles_item(),
                bn::array<uint16_t, 3>{ 0, 1, 2 }
            )
        );
        _hitbox_x_offset = -1;
        _hitbox_y_offset = 1;
        _hitbox_width = 8;
        _hitbox_height = 9;
        break;
    case EnemyType::Castabell:
        _friction = bn::fixed(0.2);
        _acceleration = bn::fixed(0.3);
        _max_speed = bn::fixed(3);
        _hp = bn::fixed(10);
        _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 0);
        break;
    case EnemyType::Plug:
        _friction = bn::fixed(0.2);
        _acceleration = bn::fixed(0.3);
        _max_speed = bn::fixed(0.4);
        _hp = bn::fixed(10);
        _sprite_anim.emplace(
            bn::sprite_animate_action<4>::forever(
                _sprite,
                10,
                bn::sprite_items::enemy_plug.tiles_item(),
                bn::array<uint16_t, 4>{ 0, 1, 0, 1 }
            )
        );
        _hitbox_x_offset = 0;
        _hitbox_y_offset = 6;
        _hitbox_width = 13;
        _hitbox_height = 12;
    break;
    default:
        _friction = bn::fixed(0.07);
        _acceleration = bn::fixed(0.3);
        _max_speed = bn::fixed(5);
        _hp = bn::fixed(5);
    break;
    }
}

bool Enemy::is_alive() {
    return _alive;
}
bool Enemy::is_dying() {
    return _dying;
}
bn::fixed_point Enemy::get_position() {
    return _position;
}
bn::fixed_point Enemy::get_velocity() {
    return _velocity;
}
bn::rect Enemy::get_hitbox() {
    return bn::rect(
    int(_position.x() + _hitbox_x_offset),
    int(_position.y() + _hitbox_y_offset),
    _hitbox_width,   // width8
    _hitbox_height    // height9
    );
}
void Enemy::set_alive(bool alive) {
    _alive = alive;
}
void Enemy::take_damage(bn::fixed damage) {
    if(_hp > 0 && _i_frames_counter <= 0 && !_dying) {
        _hp -= damage;
        _i_frames_counter = _i_frames;
        
        _damage_sprite.set_visible(true);
        _damage_sprite.set_position(_position.x(), _position.y());
        _damage_sprite.set_bg_priority(2);
        _damage_sprite.set_z_order(0);
        _damage_sprite.set_horizontal_flip(_rnd.get_bool());
        _damage_sprite.set_vertical_flip(_rnd.get_bool());

        _damage_anim.emplace(
            bn::sprite_animate_action<9>::once(
                _damage_sprite,
                1,
                bn::sprite_items::visual_enemy_damage.tiles_item(),
                bn::array<uint16_t, 9>{ 0,1,2,3,4,5,5,6,6}
            )
        );
    }
    if (_hp <= 0 && !_dying) {
        _dying = true;
        _step = 0;
        _cooldown = 0;
    }
}

void Enemy::apply_knockback(bn::fixed_point kb_velocity) {
    bn::fixed speed = bn::sqrt(kb_velocity.x() * kb_velocity.x() + kb_velocity.y() * kb_velocity.y());

    if (speed > 0) {
        bn::fixed_point direction = kb_velocity / speed;

        //optional upward bias
        //direction.set_y(direction.y() - 0.3);

        bn::fixed strength = bn::min(speed * 2, bn::fixed(6)); //speed times multiplier OR the threshold

        _knockback_velocity = direction * strength;
    }
}

void Enemy::update(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd, bn::fixed_point player_pos, bn::vector<Obstacle,
    max_obstacles>& obstacles, bn::vector<Projectile, max_projectiles>& projectiles) {
    switch (_type) {
    case EnemyType::LimeCat:
        limecat_update(top_bnd, bottom_bnd, left_bnd, right_bnd, player_pos, obstacles);
    break;
    case EnemyType::PepperGum:
        peppergum_update(player_pos, obstacles);
    break;
    case EnemyType::Castabell:
        castabell_update(obstacles);
    break;
    case EnemyType::Plug:
        plug_update(player_pos, obstacles, projectiles);
    break;
    default:
    break;
    }

    _velocity += _knockback_velocity;
    _knockback_velocity *= (bn::fixed(1) - _friction);
    
    //colission checks
    _position.set_x(_position.x() + _velocity.x()); //x collision check (FUCK THERE MUST BE A BETTER WAY TO DO THIS)
    for (Obstacle& obstacle : obstacles) {
        // Colission checks
        if (get_hitbox().intersects(obstacle.get_hitbox())) {
            _position.set_x(_position.x() - _velocity.x());
        }
    }

    _position.set_y(_position.y() + _velocity.y()); //y collision checkkkkk
    for (Obstacle& obstacle : obstacles) {
        // Colission checks
        if (get_hitbox().intersects(obstacle.get_hitbox())) {
            _position.set_y(_position.y() - _velocity.y());
        }
    }
    _sprite.set_position(bn::fixed_point(_position.x().integer(), _position.y().integer()));

    if (_i_frames_counter > 0) {
        _i_frames_counter--;
    }

    if(_damage_anim){
        _damage_anim->update();

        _damage_sprite.set_position(_position.x(), _position.y());

        if(_damage_anim->done()) {   
            _damage_sprite.set_visible(false);
            _damage_anim.reset();
        }
    }

    if (_debug) {
        bn::rect hitbox = get_hitbox();
        _spr_hitbox->set_position(hitbox.x(), hitbox.y());
        bn::fixed scale_x = bn::fixed(hitbox.width()) / 16;
        bn::fixed scale_y = bn::fixed(hitbox.height()) / 16;

        scale_x = bn::max(scale_x, bn::fixed(0.01));
        scale_y = bn::max(scale_y, bn::fixed(0.01));

        _spr_hitbox->set_horizontal_scale(scale_x);
        _spr_hitbox->set_vertical_scale(scale_y);
        _spr_hitbox->set_bg_priority(0);
    }
}

void Enemy::limecat_update(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd, bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles) {
     switch (_step) {
        case 0:
            _target = player_pos;
            _step++;
        break;
        case 1:
            if (get_distance(_target) > _max_speed) {
                move_towards(_target);
                if (bnd_collide(top_bnd, bottom_bnd, left_bnd, right_bnd)) {
                    _step++;
                }
            } else {
                _step++;
            }
        break;
        case 2:
            deaccelerate();
            bnd_collide(top_bnd, bottom_bnd, left_bnd, right_bnd);
            if (_velocity == bn::fixed_point(0,0)) {
                _cooldown = 50;
                _step++;
            }
        break;
        case 3:
            _cooldown--;
            if (_cooldown <= 0) {
                _step = 0;
            }
        break;
    }
}
void Enemy::peppergum_update(bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles) {
    if(!_dying) {
        if (_target.x() < _position.x()) {
            _sprite.set_horizontal_flip(true);
        } else {
            _sprite.set_horizontal_flip(false);
        }
        switch (_step) {
        case 0:
            deaccelerate();
            if(_cooldown == 0) {
                _cooldown = 10;
                _step++;
            }
            _cooldown--;
            break;
        case 1:
            _target = player_pos;
            move_towards(_target);
            if(_cooldown == 0) {
                _cooldown=10;
                _step=0;
            }
            _cooldown--;
            break;
        }
        _sprite_anim->update();
    } else {
        switch (_step) {
        case 0:
            _sprite_anim.emplace(
                bn::sprite_animate_action<4>::once(
                    _sprite,
                    10,
                    bn::sprite_items::enemy_peppergum.tiles_item(),
                    bn::array<uint16_t, 3>{3, 4, 5}
                )
            );
            _cooldown = 30;
            _step++;
        break;
        case 1:
            _cooldown--;
            if(_cooldown == 0) {
                _alive = false;
            }
        break;
        }
        deaccelerate();
        if (!_sprite_anim->done()) {
            _sprite_anim->update();
        }
    }
}
void Enemy::castabell_update(bn::vector<Obstacle, max_obstacles>& obstacles) {
    if(!_dying) {
        switch (_step) {
            case 0:
                _velocity += bn::fixed_point(_acceleration,0);
                cap_velocity();
                for (Obstacle& obstacle : obstacles) {
                    bn::rect hypo_hitbox = bn::rect(
                    int(_position.x()-1 + _velocity.x()),
                    int(_position.y()+1),
                    8,   // width8
                    9    // height9
                    );
                    if (hypo_hitbox.intersects(obstacle.get_hitbox())) {
                        _velocity -= bn::fixed_point(_acceleration,0);
                        _step=1;
                        _cooldown = 20;
                        _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 1);
                    }
                }
            break;
            case 1:
                deaccelerate();
                _cooldown--;
                if (_cooldown == 10) {
                    _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 2);
                } else if (_cooldown <= 0) {
                    _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 0);
                    _sprite.set_horizontal_flip(true);
                    _step=2;
                }
            break;
            case 2:
                _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 0);
                _sprite.set_horizontal_flip(true);
                _velocity -= bn::fixed_point(_acceleration,0);
                cap_velocity();
                for (Obstacle& obstacle : obstacles) {
                    bn::rect hypo_hitbox = bn::rect(
                    int(_position.x()-1 + _velocity.x()),
                    int(_position.y()+1),
                    8,   // width8
                    9    // height9
                    );
                    if (hypo_hitbox.intersects(obstacle.get_hitbox())) {
                        _velocity += bn::fixed_point(_acceleration,0);
                        _step=3;
                        _cooldown = 20;
                        _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 1);
                    }
                }
            break;
            case 3:
                deaccelerate();
                _cooldown--;
                if (_cooldown == 10) {
                    _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 2);
                } else if (_cooldown <= 0) {
                    _sprite.set_tiles(bn::sprite_items::enemy_castabell.tiles_item(), 0);
                    _sprite.set_horizontal_flip(false);
                    _step=0;
                }
            break;
        }
    } else {
        _alive = false;
    }
}
void Enemy::plug_update(bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles, bn::vector<Projectile, max_projectiles>& projectiles) {
    if(!_dying) {
        if (_facing_direction != 0 && _step < 6 && player_pos.y() < _position.y()) {
            _sprite_anim.reset();
            _sprite_anim.emplace(
                bn::sprite_animate_action<4>::forever(
                _sprite,
                10,
                bn::sprite_items::enemy_plug.tiles_item(),
                bn::array<uint16_t, 4>{ 2, 3, 2, 3 }
                )
            );
            _facing_direction = 0;
        } else if (_facing_direction != 1 && _step < 6 && player_pos.y() > _position.y()) {
            _sprite_anim.reset();
            _sprite_anim.emplace(
                bn::sprite_animate_action<4>::forever(
                _sprite,
                10,
                bn::sprite_items::enemy_plug.tiles_item(),
                bn::array<uint16_t, 4>{ 0, 1, 0, 1 }
                )
            );
            _facing_direction = 1;
        }
        switch (_step)
        {
        case 0: case 2: case 4:
            _target = player_pos;
            move_towards(_target);
            _sprite_anim->update();
            if(_cooldown == 0) {
                _cooldown = 20;
                _step++;
            }
            _cooldown--;
            break;
        case 1: case 3: //pause
            deaccelerate();
            if(_cooldown == 0) {
                if (_step == 3 && _rnd.get_unbiased_int(10) < 5) {
                    _step++;
                } else {
                    _step = 2;
                }
                _cooldown = 40;
            }
            _cooldown--;
            break;
        case 5:
            deaccelerate();
            _sprite.set_tiles(bn::sprite_items::enemy_plug.tiles_item(), 4);
            if(_cooldown == 0) {
                _step++;
                _cooldown = 0;
            }
            _cooldown--;
            break;
        case 6: case 8: case 10:
            deaccelerate();
            _target = player_pos;
            spawn_projectile(projectiles, _target, 2, 80, 5, bn::fixed_point(-3,5));
            _step++;
            _cooldown = 5;
            break;
        case 7: case 9:
            deaccelerate();
            if(_cooldown == 0) {
                _step++;
            }
            _cooldown--;
            break;
        case 11:
            deaccelerate();
            if(_cooldown == 0) {
                _step = 0;
                _cooldown = 1;
            }
            _cooldown--;
            break;
        default:
            break;
        }
    } else {
        _alive = false;
    }
}

bool Enemy::bnd_collide(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd) {
    bool collided = false;
    if (_position.y() < top_bnd) {
        _position.set_y(top_bnd);
        collided = true;
    } else if (_position.y() > bottom_bnd) {
        _position.set_y(bottom_bnd);
        collided = true;
    }
    if (_position.x() < left_bnd) {
        _position.set_x(left_bnd);
        collided = true;
    } else if (_position.x() > right_bnd) {
        _position.set_x(right_bnd);
        collided = true;
    }
    return collided;
}

bn::fixed Enemy::get_distance(bn::fixed_point final_pos) {
    bn::fixed_point direction = final_pos - _position;
    return bn::sqrt(direction.x() * direction.x() + direction.y() * direction.y());
}

void Enemy::move_towards(bn::fixed_point final_pos) {   //if it's done returns true
    bn::fixed_point direction = final_pos - _position;
    bn::fixed length = get_distance(final_pos);
    if(length > _max_speed + 1) {
        direction /= length;
        _velocity += direction * _acceleration;
    }   
    cap_velocity();
}
void Enemy::spawn_projectile(bn::vector<Projectile, max_projectiles>& projectiles, bn::fixed_point target, bn::fixed speed, bn::fixed range, bn::fixed knockback, bn::fixed_point offset) {
    if (projectiles.size() < max_projectiles) {
        bn::fixed_point direction = (target - _position)/get_distance(target);
        bn::fixed_point velocity = direction * speed;
        projectiles.push_back(Projectile(ProjectileType::Bullet, ProjectileOwner::Enemy, _position + offset, velocity, 1, range, knockback));
    }
}

void Enemy::deaccelerate() {
    _velocity *= bn::fixed(1) - _friction;
}

void Enemy::cap_velocity() {
    bn::fixed speed_sq = _velocity.x()*_velocity.x() + _velocity.y()*_velocity.y();
    if (speed_sq > _max_speed*_max_speed) {
        _velocity = (_velocity / bn::sqrt(speed_sq)) * _max_speed;
    }
}