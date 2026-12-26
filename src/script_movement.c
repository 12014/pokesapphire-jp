#include "global.h"
#include "ewram.h"
#include "script_movement.h"
#include "event_object_movement.h"
#include "task.h"
#include "util.h"

static void ScriptMovement_StartMoveObjects(u8);
static u8 GetMoveObjectsTaskId(void);
static bool8 ScriptMovement_TryAddNewMovement(u8, u8, const u8 *);
static u8 GetMovementScriptIdFromObjectEventId(u8, u8);
static bool8 IsMovementScriptFinished(u8, u8);
static void ScriptMovement_AddNewMovement(u8, u8, u8, const u8 *);
static void UnfreezeObjects(u8);
static void Task_RunScriptMovement(u8);
static void ScriptMovement_TakeStep(u8, u8, u8, const u8 *);

bool8 ScriptMovement_StartObjectMovementScript(u8 localId, u8 mapNum, u8 mapGroup, const u8 *movementScript)
{
    u8 objEventId;

    if (TryGetObjectEventIdByLocalIdAndMap(localId, mapNum, mapGroup, &objEventId))
        return TRUE;
    if (!FuncIsActiveTask(Task_RunScriptMovement))
        ScriptMovement_StartMoveObjects(50);
    return ScriptMovement_TryAddNewMovement(GetMoveObjectsTaskId(), objEventId, movementScript);
}

bool8 ScriptMovement_IsObjectMovementFinished(u8 localId, u8 mapNum, u8 mapBank)
{
    u8 objEventId;
    u8 r4;
    u8 r1;

    if (TryGetObjectEventIdByLocalIdAndMap(localId, mapNum, mapBank, &objEventId))
        return TRUE;
    r4 = GetMoveObjectsTaskId();
    r1 = GetMovementScriptIdFromObjectEventId(r4, objEventId);
    if (r1 == 16)
        return TRUE;
    return IsMovementScriptFinished(r4, r1);
}

void ScriptMovement_UnfreezeObjectEvents(void)
{
    u8 taskId;

    taskId = GetMoveObjectsTaskId();
    if (taskId != 0xFF)
    {
        UnfreezeObjects(taskId);
        DestroyTask(taskId);
    }
}

static void ScriptMovement_StartMoveObjects(u8 priority)
{
    u8 taskId;
    u8 i;

    taskId = CreateTask(Task_RunScriptMovement, priority);
    for (i = 1; i < 16; i++)
        gTasks[taskId].data[i] = 0xFFFF;
}

static u8 GetMoveObjectsTaskId(void)
{
    return FindTaskIdByFunc(Task_RunScriptMovement);
}

static bool8 ScriptMovement_TryAddNewMovement(u8 taskId, u8 objEventId, const u8 *movementScript)
{
    u8 r4;

    r4 = GetMovementScriptIdFromObjectEventId(taskId, objEventId);
    if (r4 != 16)
    {
        if (IsMovementScriptFinished(taskId, r4) == 0)
        {
            return TRUE;
        }
        else
        {
            ScriptMovement_AddNewMovement(taskId, r4, objEventId, movementScript);
            return FALSE;
        }
    }
    r4 = GetMovementScriptIdFromObjectEventId(taskId, 0xFF);
    if (r4 == 16)
    {
        return TRUE;
    }
    else
    {
        ScriptMovement_AddNewMovement(taskId, r4, objEventId, movementScript);
        return FALSE;
    }
}

static u8 GetMovementScriptIdFromObjectEventId(u8 taskId, u8 b)
{
    u8 *ptr;
    u8 i;

    ptr = (u8 *)&gTasks[taskId].data[1];
    for (i = 0; i < 16; i++, ptr++)
    {
        if (*ptr == b)
            return i;
    }
    return 16;
}

static void LoadObjectEventIdPtrFromMovementScript(u8 taskId, u8 b, u8 **c)
{
    u8 i;

    *c = (u8 *)&gTasks[taskId].data[1];
    for (i = 0; i < b; i++, (*c)++)
        ;
}

static void SetObjectEventIdAtMovementScript(u8 taskId, u8 b, u8 c)
{
    u8 *ptr;

    LoadObjectEventIdPtrFromMovementScript(taskId, b, &ptr);
    *ptr = c;  //what is this supposed to do?
}

static void LoadObjectEventIdFromMovementScript(u8 taskId, u8 b, u8 *c)
{
    u8 *ptr;

    LoadObjectEventIdPtrFromMovementScript(taskId, b, &ptr);
    *c = *ptr;
}

static void ClearMovementScriptFinished(u8 a, u8 b)
{
    u16 var = ~gBitTable[b];

    gTasks[a].data[0] &= var;
}

static void SetMovementScriptFinished(u8 taskId, u8 b)
{
    gTasks[taskId].data[0] |= gBitTable[b];
}

static bool8 IsMovementScriptFinished(u8 taskId, u8 b)
{
    u16 var = (u16)gTasks[taskId].data[0] & gBitTable[b];

    if (var != 0)
        return TRUE;
    else
        return FALSE;
}

static void npc_obj_offscreen_culling_and_flag_update(u8 a, const u8 *movementScript)
{
    const u8 **pointers = eScriptMovementPointers;

    pointers[a] = movementScript;
}

static const u8 *GetMovementScript(u8 a)
{
    const u8 **pointers = eScriptMovementPointers;

    return pointers[a];
}

static void ScriptMovement_AddNewMovement(u8 taskId, u8 b, u8 objEventId, const u8 *movementScript)
{
    ClearMovementScriptFinished(taskId, b);
    npc_obj_offscreen_culling_and_flag_update(b, movementScript);
    SetObjectEventIdAtMovementScript(taskId, b, objEventId);
}

static void UnfreezeObjects(u8 taskId)
{
    u8 *pObjEventId;
    u8 i;

    pObjEventId = (u8 *)&gTasks[taskId].data[1];
    for (i = 0; i < 16; i++, pObjEventId++)
    {
        if (*pObjEventId != 0xFF)
            UnfreezeObjectEvent(&gObjectEvents[*pObjEventId]);
    }
}

static void Task_RunScriptMovement(u8 taskId)
{
    u8 i;
    u8 var;

    for (i = 0; i < 16; i++)
    {
        LoadObjectEventIdFromMovementScript(taskId, i, &var);
        if (var != 0xFF)
            ScriptMovement_TakeStep(taskId, i, var, GetMovementScript(i));
    }
}

static void ScriptMovement_TakeStep(u8 taskId, u8 b, u8 objEventId, const u8 *d)
{
    u8 var;

    if (ObjectEventIsHeldMovementActive(&gObjectEvents[objEventId])
     && !ObjectEventClearHeldMovementIfFinished(&gObjectEvents[objEventId]))
        return;

    var = *d;
    if (var == 0xFE)
    {
        SetMovementScriptFinished(taskId, b);
        FreezeObjectEvent(&gObjectEvents[objEventId]);
    }
    else
    {
        if (!ObjectEventSetHeldMovement(&gObjectEvents[objEventId], var))
        {
            d++;
            npc_obj_offscreen_culling_and_flag_update(b, d);
        }
    }
}

