#pragma once

class FSuperManagerStyle
{
public:
	static void InitializeIcons();
	static void ShutDown();
	static FName GetStyleSetName();
	static TSharedPtr<FSlateStyleSet> GetStyleSet();
private:
	static FName SlateStyleSetName;
	static TSharedPtr<FSlateStyleSet> SlateStyleSet;
	
	static TSharedRef<FSlateStyleSet> CreateSlateStyleSet(FName StyleSetName);
};
