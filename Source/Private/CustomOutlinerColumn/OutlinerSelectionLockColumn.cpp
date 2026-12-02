#include "CustomOutlinerColumn/OutlinerSelectionLockColumn.h"

#include "ActorTreeItem.h"
#include "ISceneOutlinerTreeItem.h"
#include "SuperManager.h"
#include "CustomStyle/SuperManagerStyle.h"

SHeaderRow::FColumn::FArguments FOutlinerSelectionLockColumn::ConstructHeaderRowColumn()
{
	return
	SHeaderRow::Column(GetColumnID())
	.FixedWidth(24.f)
	.HAlignHeader(HAlign_Center)
	.VAlignHeader(VAlign_Center)
	.HAlignCell(HAlign_Center)
	.VAlignCell(VAlign_Center)
	.DefaultTooltip(FText::FromString("Press to lock actors"))
	[
		SNew(SImage)
		.ColorAndOpacity(FSlateColor::UseForeground())
		.Image(FSuperManagerStyle::GetStyleSet()->GetBrush("LevelEditor.LockSelection"))
	];
}

const TSharedRef<SWidget> FOutlinerSelectionLockColumn::ConstructRowWidget(FSceneOutlinerTreeItemRef TreeItem,
	const STableRow<FSceneOutlinerTreeItemPtr>& Row)
{
	FActorTreeItem* ActorTreeItem{TreeItem->CastTo<FActorTreeItem>()};
	if (!ActorTreeItem||!ActorTreeItem->IsValid()) {return SNullWidget::NullWidget;}
	
	
	
	return 
	SNew(SCheckBox)
		.Type(ESlateCheckBoxType::ToggleButton)
		.Style(&FSuperManagerStyle::GetStyleSet()->GetWidgetStyle<FCheckBoxStyle>
			("SceneOutliner.SelectionLock"))
		.Visibility(EVisibility::Visible)
		.HAlign(HAlign_Center)
		.IsChecked(ActorTreeItem->Actor->ActorHasTag("Locked")?
			ECheckBoxState::Checked:ECheckBoxState::Unchecked)
		.OnCheckStateChanged(this, 
			&FOutlinerSelectionLockColumn::OnRowWidgetCheckStateChanged,
			ActorTreeItem->Actor.Get());
}

void FOutlinerSelectionLockColumn::OnRowWidgetCheckStateChanged(ECheckBoxState NewState,
	AActor* ActorToChangeCheckState)
{
	FModuleManager::Get().LoadModuleChecked<FSuperManagerModule>("SuperManager").
	ProcessRowWidgetStateChange(NewState,ActorToChangeCheckState);
}
