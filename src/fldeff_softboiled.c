#include "global.h"
#include "fldeff_misc.h"
#include "menu.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_menu.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "task.h"
#include "ewram.h"

#define WINDOW_LEFT 3
#define WINDOW_RIGHT 26

// extern
extern u8 gPartyMenuMessage_IsPrinting;
extern u8 gLastFieldPokeMenuOpened;
extern u8 gPartyMenuActionState;

// Static
static void HandleStatePartyMenuAction(u8 taskId);
static void Task_ChooseNewMonForSoftboiled(u8 taskId);
static void CantUseSoftboiled(u8 taskId);
static void HandleSwitchTaskToFollowup(u8 taskId);

bool8 SetUpFieldMove_SoftBoiled(void) {
    u16 maxHp;
    u16 hp;
    u16 minHp;

    maxHp = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_MAX_HP);
    hp = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HP);

    minHp = (maxHp / 5);
    if (hp >= minHp)
    {
        return TRUE;
    }

    return FALSE;
}

void HandleDoPokemonMenuSwitch(u8 taskid) {
    ePartyMenu.unkC = HandleStatePartyMenuAction;
    ePartyMenu2.pmUnk272 = 3;
    DoPokemonMenu_Switch(taskid);
}

static void HandleStatePartyMenuAction(u8 taskId) {
    u8 userPartyId, recipientPartyId;
    u16 hp;
    struct Pokemon *pokemon;
    //struct Task *task;

    struct Sprite *sprites = gSprites;

    userPartyId = sprites[ePartyMenu.slotId].data[0];
    recipientPartyId = sprites[ePartyMenu.slotId2].data[0];

    if (userPartyId > 5 || recipientPartyId > 5)
    {
        HandleStateTaskId(taskId);
        return;
    }

    gPartyMenu.pokemon = &gPlayerParty[sprites[ePartyMenu.slotId2].data[0]];
    hp = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);

    if (hp == 0 || userPartyId == recipientPartyId || GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP) == hp)
    {
        CantUseSoftboiled(taskId);
        return;
    }

    PlaySE(SE_USE_ITEM);

    gPartyMenu.primarySelectedMonIndex = gSprites[ePartyMenu.slotId].data[0];

    pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
    gPartyMenu.pokemon = pokemon;
    gPartyMenu.secondarySelectedIndex = 0;
    gPartyMenu.unkC = -0x8000;
    gPartyMenu.unk10 = HandleSwitchTaskToFollowup;


    gTasks[taskId].data[10] = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
    gTasks[taskId].data[11] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
    gTasks[taskId].data[12] = gTasks[taskId].data[10] / 5;

    PartyMenuEraseMsgBoxAndFrame();
    gTasks[taskId].func = CB2_ShowPartyMenuForItemUse;
    ePartyMenu2.pmUnk282 = gTasks[taskId].data[11];
}

static void Task_ChooseNewMonForSoftboiled(u8 taskId) {
    if (gPartyMenuMessage_IsPrinting)
    {
        return;
    }

    Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
    PrintPartyMenuPromptText(3, 0);
    gTasks[taskId].func = HandlePartyMenuSwitchPokemonInput;
}

static void CantUseSoftboiled(u8 taskId) {
    gPartyMenuActionState = 0;
    PartyMenuEraseMsgBoxAndFrame();
    DisplayPartyMenuMessage(gOtherText_CantUseOnPoke, 1);
    gTasks[taskId].func = Task_ChooseNewMonForSoftboiled;
}

static void HandleSwitchTaskToFollowup(u8 taskId)
{
    InitPartyMonBackgroundStandard();
    ePartyMenu2.unk261 = 2;
    DestroySprite(&gSprites[ePartyMenu.slotId]);
    Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
    PrintPartyMenuPromptText(0, 0);
    SwitchTaskToFollowupFunc(ePartyMenu.unk0);
}
