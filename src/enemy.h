#ifndef ENEMY_H
#define ENEMY_H

#include "bn_sprite_ptr.h"
#include "bn_fixed_point.h"
#include "bn_fixed.h"
#include "bn_rect.h"
#include "bn_sprite_animate_actions.h"
#include "bn_optional.h"
#include "obstacle.h"
#include "bn_vector.h"
#include "bn_random.h"
#include "projectile.h"

//6 +
//25*2 50
//


constexpr int max_enemies = 20;

enum class EnemyType {
    LimeCat,
    PepperGum,
    Castabell,
    Plug
};

class Enemy {
public:
    Enemy(EnemyType type, bn::fixed_point position, bn::random& rnd);
    bn::rect get_hitbox();
    bn::fixed_point get_position();
    bn::fixed_point get_velocity();
    bool is_alive();
    bool is_dying();
    void set_alive(bool alive);
    bn::fixed get_distance(bn::fixed_point final_pos);
    void apply_knockback(bn::fixed_point kb_velocity);
    void take_damage(bn::fixed damage);
    void update(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd, bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles, bn::vector<Projectile, max_projectiles>& projectiles);
private:
    //debug
    int _facing_direction;
    bn::optional<bn::sprite_ptr> _spr_hitbox;
    bool _debug;
    EnemyType _type;
    bool _alive;
    bn::optional<bn::sprite_animate_action<4>> _sprite_anim;
    bn::sprite_ptr _sprite;
    
    bn::random _rnd;
    bool _dying;
    bn::fixed_point _position;
    bn::fixed_point _velocity;
    bn::fixed_point _knockback_velocity;
    bn::fixed_point _target;
    bn::fixed _friction;
    bn::fixed _acceleration;
    bn::fixed _max_speed;
    bn::fixed _hp;
    int _cooldown;
    int _step;
    int _i_frames;
    int _i_frames_counter;
    int _hitbox_x_offset;
    int _hitbox_y_offset;
    int _hitbox_width;
    int _hitbox_height;

    bn::sprite_ptr _damage_sprite;
    bn::optional<bn::sprite_animate_action<9>> _damage_anim;
    //Functions
    void initial_setup();
    bool bnd_collide(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd);
    void move_towards(bn::fixed_point final_pos);
    void deaccelerate();
    void cap_velocity();
    void spawn_projectile(bn::vector<Projectile, max_projectiles>& projectiles,
        bn::fixed_point target, bn::fixed speed, bn::fixed range, bn::fixed knockback,
        bn::fixed_point offset);

    //updates
    void limecat_update(int top_bnd, int bottom_bnd, int left_bnd, int right_bnd, bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles);
    void peppergum_update(bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles);
    void castabell_update(bn::vector<Obstacle, max_obstacles>& obstacles);
    void plug_update(bn::fixed_point player_pos, bn::vector<Obstacle, max_obstacles>& obstacles, bn::vector<Projectile, max_projectiles>& projectiles);

};

#endif