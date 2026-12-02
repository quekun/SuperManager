#pragma once
#include "ISceneOutlinerColumn.h"

class FOutlinerSelectionLockColumn : public ISceneOutlinerColumn
{
public:
	FOutlinerSelectionLockColumn(ISceneOutliner& SceneOutliner){}
	
	//add static func GetID() which  RegisterDefaultColumnType need 
	static FName GetID() { return FName("SelectionLock"); }
	
	virtual FName GetColumnID() override {return GetID();}
	
	virtual SHeaderRow::FColumn::FArguments ConstructHeaderRowColumn() override;
	
	virtual const TSharedRef< SWidget > ConstructRowWidget(
		FSceneOutlinerTreeItemRef TreeItem,
		const STableRow<FSceneOutlinerTreeItemPtr>& Row) override;
	
	void OnRowWidgetCheckStateChanged(ECheckBoxState NewState,
		AActor* ActorToChangeCheckState);
};
