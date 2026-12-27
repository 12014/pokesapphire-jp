#ifndef GUARD_MYSTERY_EVENT_SCRIPT_H
#define GUARD_MYSTERY_EVENT_SCRIPT_H

enum {
    MEVENT_STATUS_LOAD_OK,
    MEVENT_STATUS_LOAD_ERROR,
    MEVENT_STATUS_SUCCESS,
    MEVENT_STATUS_FAILURE,
    MEVENT_STATUS_FF = 0xFF
};

#define MEVENT_LANGUAGE_JAPANESE (1 << 0)
#define MEVENT_VERSION_RUBY      (1 << 7)
#define MEVENT_VERSION_SAPPHIRE  (1 << 8)

#ifndef __ASSEMBLER__
u32 RunMysteryEventScript(u8 *script);
void SetMysteryEventScriptStatus(u32 status);
u16 GetRecordMixingGift(void);
bool8 TrySetMysteryEventScriptCRC(u8 *script, const u8 *sourceScript);
bool8 TrySetMysteryEventScriptChecksum(u8 *script, const u8 *sourceScript);

#endif // !__ASSEMBLER__

#endif // GUARD_MYSTERY_EVENT_SCRIPT_H
