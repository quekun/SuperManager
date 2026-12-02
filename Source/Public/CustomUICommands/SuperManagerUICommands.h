#pragma once

class FSuperManagerUICommands : public TCommands<FSuperManagerUICommands>
{
public:
	FSuperManagerUICommands() : TCommands<FSuperManagerUICommands>(
		FName("SuperManager"),
		FText::FromString("Super Manager UI Commands"),
		NAME_None,
		TEXT("SuperManager")
	) {}
	
	virtual void RegisterCommands();
	
	TSharedPtr<FUICommandInfo> LockActorSection;
	TSharedPtr<FUICommandInfo> UnlockActorSection;
	
};
