#include "console.h"
#include "colors.h"
#include "defs.h"
#include <string.h>
#include "actor-funcs/actor-basic.h"

HashMap* consoleCommands;

extern Map map;
extern GameSettings game_settings;

typedef struct {
    size_t i;
    char cmds[32][32];
} CommandList;
CommandList command_list;

void Console_Println(Console* console, const char* str) {
    memcpy(console->log[console->log_amm++], str, CONSOLE_STRING_COMMAND_MAX_CHAR);

    if (console->log_amm >= CONSOLE_MAX_COMMANDS) {
        console->log_amm = CONSOLE_MAX_COMMANDS-1;
        
        for (int i=1;i<CONSOLE_MAX_COMMANDS;i++) {
            memcpy(console->log[i-1], console->log[i], CONSOLE_STRING_COMMAND_MAX_CHAR);
        }
    }
}

static void Console_FireCurrentCommand(Console* console) {
    ConsoleArg arg = {0};

    char print[32] = ">";
    Console_Println(console, strcat(print, console->current_command));

    char* token = strtok(console->current_command, " \t\n");
    while (token != NULL && arg.argc < CONSOLE_MAX_ARGV - 1) {
        arg.argv[arg.argc++] = token;
        token = strtok(NULL, " \t\n");
    }

    HashMapItem* item = HashMap_get(consoleCommands, arg.argv[0]);

    console->current_command[0] = '\0';

    if (item == NULL || item->value.value == NULL) {
        Console_Println(console, "Unknown Command!");
        return;
    }

    void (*func_ptr)(ConsoleArg,Console*) = (void (*)(ConsoleArg, Console*))item->value.value;
    func_ptr(arg, console);

}

void Console_ReadTextInput(Console* console, SDL_Event input) {
    if (input.type == SDL_KEYDOWN && input.key.keysym.scancode == SDL_SCANCODE_GRAVE) console->b_visible = !console->b_visible;

    if (!console->b_visible) return;

    if (input.type == SDL_QUIT) exit(0);

    if (input.type == SDL_KEYDOWN) {
        if (input.key.keysym.scancode == SDL_SCANCODE_BACKSPACE) {
            size_t len = strnlen(console->current_command, CONSOLE_STRING_COMMAND_MAX_CHAR);
            len = (len>1)?len:1;
            console->current_command[len - 1] = '\0';
        }
        if (input.key.keysym.scancode == SDL_SCANCODE_RETURN) {
            Console_FireCurrentCommand(console);
        }

    }

    if (input.type != SDL_TEXTINPUT) return;

    if (input.text.text[0] == '`') return;

    strncat(console->current_command, input.text.text, CONSOLE_STRING_COMMAND_MAX_CHAR);
}

void Console_Render(App* app, Console* console) {
    if (!console->b_visible) return;

    renderRect(app, console->rect);
    renderText(app, getImageData("font2.png"), 5, 8, console->current_command, console->rect.x+2, console->rect.y+console->rect.h-10, 1, C_WHITE);

    for (int i=0; i<console->log_amm; i++) {
        renderText(app, getImageData("font2.png"), 5, 8, console->log[i], console->rect.x+2, console->rect.y+console->rect.h-10-((console->log_amm-i)*10), 1, C_GRAY);
    }
}

void Console_Update(Console* console) {

}

static void command_clear(ConsoleArg arg, Console* console) {
    memset(console->log, 0, sizeof(console->log));
}

static void command_settex(ConsoleArg arg, Console* console) {
    if (arg.argc != 3) {
        Console_Println(console, "settex usage: \"settex <NAME> <INDEX>\"");
        return;
    }
    char* endptr;
    long idx = strtol(arg.argv[2], &endptr, 10);

    if (endptr == arg.argv[2]) {
        Console_Println(console, "settex usage: \"settex <NAME> <INDEX>\"");
        return;
    }

    Map_setFaceTexIdx(&map, arg.argv[1], idx);

    Map_initFaceTexData(&map);
}

static void command_setidx(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "setidx usage: \"setidx <INDEX>\"");
        return;
    }

    char* endptr;
    long idx = strtol(arg.argv[1], &endptr, 10);

    if (endptr == arg.argv[1]) {
        Console_Println(console, "idxset usage: \"idxset <INDEX>\"");
        return;
    }

    game_settings.face_place_idx = idx;
}

static void command_savemap(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "savemap usage: \"idxset <NAME>\"");
        return;
    }
    
    Map_writeToFile(&map, arg.argv[1]);
}

static void command_loadmap(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "loadmap usage: \"idxset <NAME>\"");
        return;
    }

    Map_readFromFile(&map, arg.argv[1]);
}

static void command_setsetting(ConsoleArg arg, Console* console) {
    if (arg.argc != 3) {
        Console_Println(console, "setsetting usage: \"setsetting <SETITNG> <VALUE>\"");
        return;
    }

    enum type {TYPE_int, TYPE_double};
    
    struct entry {const char* name; void* var_ptr; enum type type;};

    struct entry entries[] = {
        #define X(t, n) (struct entry){.name = #n, .var_ptr = &game_settings.n, .type = TYPE_##t},

        GAME_SETTINGS

        #undef X
    };

    struct entry entry;
    for (int i=0;i<sizeof(entries)/sizeof(struct entry);i++) {
        if(strcmp(entries[i].name, arg.argv[1]) == 0) entry = entries[i];
    }
    if (entry.var_ptr == NULL) {
        Console_Println(console, "could not find variable in game settings");
        return;
    }

    switch(entry.type) {
        case TYPE_int:
            *(int*)entry.var_ptr = strtol(arg.argv[2], NULL, 10);
            break;
        case TYPE_double:
            *(double*)entry.var_ptr = strtod(arg.argv[2], NULL);
            break;
        default:
            Console_Println(console, "unknown variable type!");
            break;
    }
}

static void command_resetmap(ConsoleArg arg, Console* console) {
    memset(&map.mapH, 0, sizeof(map.mapH));
    memset(&map.mapV, 0, sizeof(map.mapV));
    for (int i=0;i<sizeof(map.mapT)/sizeof(MapTileAttr);i++) {
        map.mapT[i] = (MapTileAttr){.clng_type = 0, .flor_type = 0, .light_lvl = 255};
    }
}

static void command_setallflor(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "setallflor usage: setallflor <INDEX>");
        return;
    }

    long l = strtol(arg.argv[1], NULL, 10);

    for (int i=0;i<sizeof(map.mapT)/sizeof(MapTileAttr);i++) {
        map.mapT[i].flor_type = l;
    }
}
static void command_setallclng(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "setallclng usage: setallclng <INDEX>");
        return;
    }

    long l = strtol(arg.argv[1], NULL, 10);

    for (int i=0;i<sizeof(map.mapT)/sizeof(MapTileAttr);i++) {
        map.mapT[i].clng_type = l;
    }
}
static void command_setalllght(ConsoleArg arg, Console* console) {
    if (arg.argc != 2) {
        Console_Println(console, "setalllght usage: setalllght <INDEX>");
        return;
    }

    long l = strtol(arg.argv[1], NULL, 10);

    for (int i=0;i<sizeof(map.mapT)/sizeof(MapTileAttr);i++) {
        map.mapT[i].light_lvl = l;
    }
}

static void command_spawnact(ConsoleArg arg, Console* console) {
    InitBasicActor(&map);
}

static void command_spawnimg(ConsoleArg arg, Console* console) {
    if (arg.argc != 5) {
        Console_Println(console, "spawnimg usage: spawnimg <IMG NAME> <X POS> <Y POS> <SIZE>");
        return;
    }
    char img_name[MAX_SPRITE_IMG_KEY_CHAR];
    float pos[2] = {
        strtof(arg.argv[2], NULL),
        strtof(arg.argv[3], NULL),
    };

    strncpy(img_name, arg.argv[1], MAX_SPRITE_IMG_KEY_CHAR);

    Map_addBasicSprite(&map, img_name, 1, strtof(arg.argv[4], NULL), 0, pos);
}

static void command_help(ConsoleArg arg, Console* console) {
    for(int i=0;i<command_list.i;i++) {
        Console_Println(console, command_list.cmds[i]);
    }
}

static inline void CommandList_add(const char* cmd) {
    strncpy(command_list.cmds[command_list.i++], cmd, 32);
}

void ConsoleCommands_Init() {
    consoleCommands = HashMap_init();

    HashMap_set(consoleCommands, "clear", command_clear, sizeof(command_clear));
    CommandList_add("clear");

    HashMap_set(consoleCommands, "settex", command_settex, sizeof(command_settex));
    CommandList_add("settex");
    
    HashMap_set(consoleCommands, "setidx", command_setidx, sizeof(command_setidx));
    CommandList_add("setidx");
    
    HashMap_set(consoleCommands, "savemap", command_savemap, sizeof(command_savemap));
    CommandList_add("savemap");
    
    HashMap_set(consoleCommands, "loadmap", command_loadmap, sizeof(command_loadmap));
    CommandList_add("loadmap");
    
    HashMap_set(consoleCommands, "resetmap", command_resetmap, sizeof(command_resetmap));
    CommandList_add("resetmap");
    
    HashMap_set(consoleCommands, "setsetting", command_setsetting, sizeof(command_setsetting));
    CommandList_add("setsetting");
    
    HashMap_set(consoleCommands, "setallflor", command_setallflor, sizeof(command_setallflor));
    CommandList_add("setallflor");
    
    HashMap_set(consoleCommands, "setallclng", command_setallclng, sizeof(command_setallclng));
    CommandList_add("setallclng");
    
    HashMap_set(consoleCommands, "setalllght", command_setalllght, sizeof(command_setalllght));
    CommandList_add("setalllght");
    
    HashMap_set(consoleCommands, "spawnact", command_spawnact, sizeof(command_spawnact));
    CommandList_add("spawnact");
    
    HashMap_set(consoleCommands, "spawnimg", command_spawnimg, sizeof(command_spawnimg));
    CommandList_add("spawnimg");

    HashMap_set(consoleCommands, "help", command_help, sizeof(command_help));
}