#include "CustomUICommands/SuperManagerUICommands.h"

#define LOCTEXT_NAMESPACE "FSuperManagerModule"

void FSuperManagerUICommands::RegisterCommands()
{
	UI_COMMAND(
	LockActorSection,
	"Lock Actor Section",
	"Once Lock Actor, can no longer select actor",
	EUserInterfaceActionType::Button,
	FInputChord(EKeys::W,EModifierKey::Alt)
	)
	
	UI_COMMAND(
	UnlockActorSection,
	"Unlock Actor Section",
	"Once Unlock Actor, can select actor again",
	EUserInterfaceActionType::Button,
	FInputChord(EKeys::W,EModifierKey::Alt|EModifierKey::Shift)
	)
}

#undef LOCTEXT_NAMESPACE
