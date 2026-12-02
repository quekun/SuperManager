#include "CustomStyle/SuperManagerStyle.h"

#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyleRegistry.h"

FName FSuperManagerStyle::SlateStyleSetName{FName("SuperManagerStyleSet")};
TSharedPtr<FSlateStyleSet> FSuperManagerStyle::SlateStyleSet{nullptr};

void FSuperManagerStyle::InitializeIcons()
{
	if (!SlateStyleSet.IsValid())
	{
		SlateStyleSet=CreateSlateStyleSet(SlateStyleSetName);
		FSlateStyleRegistry::RegisterSlateStyle(*SlateStyleSet);
	}
}

void FSuperManagerStyle::ShutDown()
{
	if (SlateStyleSet.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*SlateStyleSet);
		SlateStyleSet.Reset();
	}
}

FName FSuperManagerStyle::GetStyleSetName()
{
	return SlateStyleSetName;
}

TSharedPtr<FSlateStyleSet> FSuperManagerStyle::GetStyleSet()
{
	return SlateStyleSet;
}

TSharedRef<FSlateStyleSet> FSuperManagerStyle::CreateSlateStyleSet(FName StyleSetName)
{
	TSharedRef<FSlateStyleSet> CutsomStyleSet=MakeShareable(new FSlateStyleSet(StyleSetName));
	
	FString IconDir{IPluginManager::Get().FindPlugin(TEXT("SuperManager"))
	->GetBaseDir()/"Resources"};
	
	CutsomStyleSet->SetContentRoot(IconDir);
	
	FVector2D IconSize(16.0f, 16.0f);
	CutsomStyleSet->Set("ContentBrower.DeleteUnusedAsset",
		new FSlateImageBrush(IconDir/"DeleteUnusedAsset.png",IconSize));
	CutsomStyleSet->Set("ContentBrower.DeleteEmptyFolders",
		new FSlateImageBrush(IconDir/"DeleteEmptyFolders.png",IconSize));
	CutsomStyleSet->Set("ContentBrower.AdvanceDeletion",
		new FSlateImageBrush(IconDir/"AdvanceDeletion.png",IconSize));
	CutsomStyleSet->Set("LevelEditor.LockSelection",
		new FSlateImageBrush(IconDir/"SelectionLock.png",IconSize));
	CutsomStyleSet->Set("LevelEditor.UnlockSelection",
		new FSlateImageBrush(IconDir/"SelectionUnlock.png",IconSize));
	
	FCheckBoxStyle CheckBoxStyle{
		FCheckBoxStyle()
	.SetPadding(FMargin(10.f))
	.SetCheckBoxType(ESlateCheckBoxType::ToggleButton)
	//set unchecked image
	.SetUncheckedImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::White25))
	.SetUncheckedHoveredImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::AccentBlue))
	.SetUncheckedPressedImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::Foreground))
	//set check image
	.SetCheckedImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::Foreground))
	.SetCheckedHoveredImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::AccentGray))
	.SetCheckedPressedImage(FSlateImageBrush(IconDir/"SelectionLock.png",
		CoreStyleConstants::Icon16x16,FStyleColors::AccentBlack))
	};
		
	
	CutsomStyleSet->Set("SceneOutliner.SelectionLock",CheckBoxStyle);
	
	return CutsomStyleSet;
}
