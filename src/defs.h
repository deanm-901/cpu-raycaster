#ifndef DEFS_H
#define DEFS_H

#include "stdint.h"

#define SCREEN_WIDTH  560 //280
#define SCREEN_HEIGHT 420 //210
#define SCREEN_RESOLUTION_SCALE 1
#define SCREEN_NAME "Raycaster"

#define MAP_REP_SCALE 12
#define MAP_REP_PLAYER_SIZE 3

#define MAP_MAX_X 32
#define MAP_MAX_Y 32

#define MAP_MAX_H MAP_MAX_X*(MAP_MAX_Y+1)
#define MAP_MAX_V MAP_MAX_Y*(MAP_MAX_X+1)

enum Axes {
    X = 0,
    Y = 1,
    Z = 2
};

#define PI 3.14159

#define true 1
#define false 0

#define RAYCAST_MAX_DIST 100.0

#define DEG_TO_RAD 0.0174532925
#define RAD_TO_DEG 57.29578

#define RAYCAST_RES 1

#define MAX_IMAGE_COUNT 128
#define MAX_FACETYPE_COUNT 128

#define PLAYER_COLLISION_RADIUS 1

#define TEXTURE_ATLAS_W 32
#define TEXTURE_ATLAS_H 32

#define FOG_MAX_DIST 20.0f
#define FOG_SUB_AMM 0.4f

#define PLAYER_FRICTION 10

#define GAME_SETTINGS \
    X(int, b_debug) \
    X(int, b_limit_pitch) \
    X(int, b_enable_pitch) \
    X(int, b_limit_framerate) \
    X(int, b_map_editor) \
    X(double, mouse_sens) \
    X(double, fov) \
    X(int, face_place_idx) // map editor settings

// settings
typedef struct _GameSettings {
    #define X(type, name) type name;

    GAME_SETTINGS

    #undef X
} GameSettings;

#define GameSettings_SetDefault(X) X = (GameSettings){.b_debug = 1, .b_limit_pitch = 0, .b_enable_pitch = 1, .b_limit_framerate = 0, .mouse_sens = 0.00045, .fov = 60.0*DEG_TO_RAD};

int coordToIndex(int x, int y, int width);
void indexToCoord(int index, int width, int* x, int* y);

float lerp(float v0, float v1, float t);

int currentRssBytes(uint64_t *bytes);

// hey! I know this!
float Q_rsqrt(float num);

#endif