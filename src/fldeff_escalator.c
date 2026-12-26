#include "global.h"
#include "task.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "constants/metatile_labels.h"

extern u8 gEscalatorTaskId;
void SetEscalatorMetatile(u8 taskId, const s16 *list, u16 c)
{
    s16 r5 = gTasks[taskId].data[4] - 1;
    s16 r3 = gTasks[taskId].data[5] - 1;
    s16 r4 = gTasks[taskId].data[1];
    s16 y;
    s16 x;
    
    if (gTasks[taskId].data[2] == 0)
    {
        for (y = 0; y < 3; y++)
        {
            for (x = 0; x < 3; x++)
            {
                s16 metatileId = MapGridGetMetatileIdAt(r5 + x, r3 + y);
                
                if (list[r4] == metatileId)
                {
                    if (r4 != 2)
                        MapGridSetMetatileIdAt(r5 + x, r3 + y, c | list[r4 + 1]);
                    else
                        MapGridSetMetatileIdAt(r5 + x, r3 + y, c | list[0]);
                }
            }
        }
    }
    else
    {
        for (y = 0; y < 3; y++)
        {
            for (x = 0; x < 3; x++)
            {
                s16 metatileId = MapGridGetMetatileIdAt(r5 + x, r3 + y);
                
                if (list[2 - r4] == metatileId)
                {
                    if (r4 != 2)
                        MapGridSetMetatileIdAt(r5 + x, r3 + y, c | list[1 - r4]);
                    else
                        MapGridSetMetatileIdAt(r5 + x, r3 + y, c | list[2]);
                }
            }
        }
    }
}

const u16 sEscalatorMetatiles_1F_0[] =
{
    METATILE_ID(PokemonCenter, Escalator1F_Tile0_Frame2),
    METATILE_ID(PokemonCenter, Escalator1F_Tile0_Frame1),
    METATILE_ID(PokemonCenter, Escalator1F_Tile0_Frame0),
};

const u16 sEscalatorMetatiles_1F_1[] =
{
    METATILE_ID(PokemonCenter, Escalator1F_Tile1_Frame2),
    METATILE_ID(PokemonCenter, Escalator1F_Tile1_Frame1),
    METATILE_ID(PokemonCenter, Escalator1F_Tile1_Frame0),
};

const u16 sEscalatorMetatiles_1F_2[] =
{
    METATILE_ID(PokemonCenter, Escalator1F_Tile2_Frame2),
    METATILE_ID(PokemonCenter, Escalator1F_Tile2_Frame1),
    METATILE_ID(PokemonCenter, Escalator1F_Tile2_Frame0),
};

const u16 sEscalatorMetatiles_1F_3[] =
{
    METATILE_ID(PokemonCenter, Escalator1F_Tile3_Frame2),
    METATILE_ID(PokemonCenter, Escalator1F_Tile3_Frame1),
    METATILE_ID(PokemonCenter, Escalator1F_Tile3_Frame0),
};

const u16 sEscalatorMetatiles_2F_0[] =
{
    METATILE_ID(PokemonCenter, Escalator2F_Tile0_Frame0),
    METATILE_ID(PokemonCenter, Escalator2F_Tile0_Frame1),
    METATILE_ID(PokemonCenter, Escalator2F_Tile0_Frame2),
};

const u16 sEscalatorMetatiles_2F_1[] = {
    METATILE_ID(PokemonCenter, Escalator2F_Tile1_Frame0),
    METATILE_ID(PokemonCenter, Escalator2F_Tile1_Frame1),
    METATILE_ID(PokemonCenter, Escalator2F_Tile1_Frame2)
};

const u16 sEscalatorMetatiles_2F_2[] = {
    METATILE_ID(PokemonCenter, Escalator2F_Tile2_Frame0),
    METATILE_ID(PokemonCenter, Escalator2F_Tile2_Frame1),
    METATILE_ID(PokemonCenter, Escalator2F_Tile2_Frame2)
};

void Task_DrawEscalator(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    data[3] = 1;

    switch (data[0])
    {
        case 0:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_1F_0, 0);
            break;
        case 1:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_1F_1, 0);
            break;
        case 2:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_1F_2, MAPGRID_COLLISION_MASK);
            break;
        case 3:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_1F_3, 0);
            break;
        case 4:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_2F_0, MAPGRID_COLLISION_MASK);
            break;
        case 5:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_2F_1, 0);
            break;
        case 6:
            SetEscalatorMetatile(taskId, sEscalatorMetatiles_2F_2, 0);
            break;
    }

    data[0] = (data[0] + 1) & 7;
    if (!data[0])
    {
        DrawWholeMapView();
        data[1] = (data[1] + 1) % 3;
        data[3] = 0;
    }
}

u8 CreateEscalatorTask(u16 var)
{
    u8 taskId = CreateTask(Task_DrawEscalator, 0);
    s16 *data = gTasks[taskId].data;

    PlayerGetDestCoords(&data[4], &data[5]);
    data[0] = 0;
    data[1] = 0;
    data[2] = var;
    Task_DrawEscalator(taskId);
    return taskId;
}

void InitEscalatorId(u8 var)
{
    gEscalatorTaskId = CreateEscalatorTask(var);
}

void StopEscalator(void)
{
    DestroyTask(gEscalatorTaskId);
}

bool8 IsEscalatorMoving(void)
{
    if (gTasks[gEscalatorTaskId].data[3] == 0 && gTasks[gEscalatorTaskId].data[1] == 2)
        return FALSE;
    else
        return TRUE;
}
