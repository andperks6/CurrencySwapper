# VR Address Notes (2.2.2)

All hook sites were checked against a Steamless-decrypted SkyrimVR.exe (1.4.15): each target is an
`E8` call to the expected function, with arguments that match the hook's signature. IDs are SE/VR
Address Library IDs. Offsets that differ from AE were taken from the VR disassembly. They are not
guesses from AE.

| Hook | AE ID, offset | VR ID, offset | VR call target |
|------|---------------|---------------|----------------|
| **Barter** | | | |
| GetPlayerGold | 50957, 0x69 | 50013, 0x69 | Actor::GetGoldAmount |
| GetVendorGold | 50957, 0x139 | 50013, 0x139 | ExtraContainerChanges::Data::GetGoldAmount |
| GetGoldFromSale | 50951, 0x257 | 50007, 0x257 | LookupFormByID |
| GetGoldFromPurchase | 50951, 0x121 | 50007, 0x121 | (15877) |
| RawDeal | 50952, 0xB1 | 50008, 0xB1 | (10978) |
| RejectedDeal | 50951, 0x1A7 | 50007, 0x1A7 | DebugNotification |
| RecalcVendorGold | 50957, 0x2F7 | 50013, 0x2F7 | GFx invoke (80520) |
| ShowBarterMenu | 50955, 0x21 | 50011, 0x21 | (36477) |
| **Training** (re-enabled in 2.2.2) | | | |
| SetupTrainingMenu | 52666, 0x17E | 51792, 0x17F | TrainingMenu::UpdateText |
| GetPlayerGold | 52667, 0x96 | 51793, 0x8F | Actor::GetGoldAmount |
| CalculateTrainingCost | 52667, 0x87 | 51793, 0x80 | CalculateTrainingCost |
| RemovePlayerGold | 52667, 0xC3 | 51793, 0xB9 | PlayerCharacter remove-gold (36511) |
| SendNotEnoughGoldMessage | 52667, 0x1BB | 51793, 0x12E | DebugNotification |
| CalculateTrainingCostTextUpdate | 52668, 0x291 | 51794, 0x294 | CalculateTrainingCost |
| UpdateTrainingCurrency | 52668, 0x31B | 51794, 0x31E | Actor::GetGoldAmount |
| **Crime** (new in 2.2.x) | | | |
| CanPayCrimeGold | 21704, 0x3C | 21247, 0x42 ¹ | Actor::GetGoldAmount |
| PayFine → RemoveBountyCurrency | 40659, 0x12B | 39573, 0x15F ¹ | PlayerCharacter remove-gold (36511) |
| **Notifications** (new in 2.2.x) | | | |
| ItemAddedNotification | 16127, 0x182 | 15887, 0x178 ¹ | inventory-change notification (50741) |

¹ Not in VR Address Library 0.319.0 or older. Added by
https://github.com/alandtse/skyrim_vr_address_library/pull/414. Do not release this plugin
until a library release has these ids. Older libraries fail at load with "failed to find in address library".

## VR-specific deviations from upstream

- `ShowTutorialMessage` (Papyrus): CommonLibVR has no `TutorialMenu::OpenMenu(BGSMessage*)`, and the
  tutorials-shown array has no known VR address. On VR the message text is shown in a plain message box instead.
- `SendHUDMessage::ShowHUDMessage` is shimmed to `RE::DebugNotification` (same engine function, ID 52050).
- REX logging, `REX::TSingleton`, `REL::Pattern` and `REL::GetTrampoline` are shimmed in `src/Common/PCH.h`.
- The trampoline is allocated in `Hooks::Install()`, because CommonLibVR's `SKSE::Init` takes no trampoline options.
- `CurrencySwapper.log` is written in Release builds too.
