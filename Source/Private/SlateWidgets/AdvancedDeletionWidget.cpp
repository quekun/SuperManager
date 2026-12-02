#include "SlateWidgets/AdvancedDeletionWidget.h"

#include "DebugHeader.h"
#include "EditorAssetLibrary.h"
#include "SuperManager.h"

#define ListAll "List all available assets"
#define ListUnuse "List all unused assets"
#define ListSame "List all same name assets"

void SAdvancedDeletionTab::Construct(const FArguments& InArgs)
{
	bCanSupportFocus=true;
	
	ItemsSources.Add(MakeShared<FString>(ListAll));
	ItemsSources.Add(MakeShared<FString>(ListUnuse));
	ItemsSources.Add(MakeShared<FString>(ListSame));
	AssetDatasToDelete.Empty();
	CheckBoxes.Empty();
	
	StoredAssetDatas=InArgs._AssetDataList;
	AssetDatasToList=StoredAssetDatas;
	
	FSlateFontInfo FontInfo{FCoreStyle::Get().GetFontStyle(TEXT("EmbossedText"))};
	FontInfo.Size=30.f;
	
	ChildSlot
	[
		SNew(SVerticalBox)
		//first slot for title
		+SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString("Advanced Deletion"))
			.Font(FontInfo)
			.ColorAndOpacity(FColor::White)
			.Justification(ETextJustify::Center)
		]
		//second slot for drop-down specified conditions
		+SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.AutoWidth()
			[
				ConstructComboBox()
			]
		]
		//third slot for scroll assets list
		+SVerticalBox::Slot()
		.VAlign(VAlign_Fill)
		[
			SNew(SScrollBox)
			
			+SScrollBox::Slot()
			[
				ConstructListView()
			]
		]
		//fourth slot for 3 bottons
		+SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			[
				ConstructDeleteAllButton("Delete All")
			]
			+SHorizontalBox::Slot()
			[
				ConstructSelectAllButton("Select All")
			]
			+SHorizontalBox::Slot()
			[
				ConstructCancelSelectAllButton("Cancel Select All")
			]
		]
	];
}
#pragma region RowForComboBox
TSharedRef<SComboBox<TSharedPtr<FString>>> SAdvancedDeletionTab::ConstructComboBox()
{
	return 
	SNew(SComboBox<TSharedPtr<FString>>)
		.OptionsSource(&ItemsSources)
		.OnGenerateWidget(this,&SAdvancedDeletionTab::OnGenerateOptionContent)
		.OnSelectionChanged(this,&SAdvancedDeletionTab::OnSectionContentChanged)
		[
			SAssignNew(TextBlock,STextBlock)
			.Text(FText::FromString("List Assets Options"))   //initial content
		];
}

TSharedRef<SWidget> SAdvancedDeletionTab::OnGenerateOptionContent(TSharedPtr<FString> SourceItem)
{
	return
	SNew(STextBlock)
	.Text(FText::FromString(*SourceItem.Get()));
}

void SAdvancedDeletionTab::OnSectionContentChanged(TSharedPtr<FString> SelectedOption, ESelectInfo::Type SelectInfo)
{
	TextBlock->SetText(FText::FromString(*SelectedOption.Get()));
	FSuperManagerModule& SuperManagerModule{
		FModuleManager::Get().LoadModuleChecked<FSuperManagerModule>("SuperManager")
	};
	FString Option{*SelectedOption.Get()};
	if (Option==ListAll)
	{
		AssetDatasToList=StoredAssetDatas;
	}
	else if (Option==ListUnuse)
	{
		SuperManagerModule.FilterUnusedAssets(StoredAssetDatas,AssetDatasToList);
	}
	else if (Option==ListSame)
	{
		SuperManagerModule.ShowSameNameAssets(StoredAssetDatas,AssetDatasToList);
	}
	CheckBoxes.Empty();
	AssetDatasToDelete.Empty();
	ListView->RebuildList();
}
		

#pragma endregion

#pragma region  RowsForListView
TSharedRef<SListView<TSharedPtr<FAssetData>>> SAdvancedDeletionTab::ConstructListView()
{
	ListView=SNew(SListView<TSharedPtr<FAssetData>>)
			.ListItemsSource(&AssetDatasToList)
			.OnGenerateRow(this, &SAdvancedDeletionTab::OnRowGenerated)
			.OnMouseButtonClick(this,&SAdvancedDeletionTab::OnRowMouseButtonClicked);
	return ListView.ToSharedRef();
}


TSharedRef<ITableRow> SAdvancedDeletionTab::OnRowGenerated(TSharedPtr<FAssetData> AssetData,
                                                           const TSharedRef<STableViewBase>& OwnerTable)
{
	if (!AssetData.IsValid()) {return SNew(STableRow<TSharedPtr<FAssetData>>,OwnerTable);}
	
	return 
	SNew(STableRow<TSharedPtr<FAssetData>>,OwnerTable)
		[
			SNew(SHorizontalBox)
			
			//first slot for checkbox
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Center)
			.FillWidth(0.05f)
			[
				ConstructCheckBox(AssetData)
			]
			

			//second slot for asset class name
			+SHorizontalBox::Slot()
			.FillWidth(0.7f)
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Fill)
			[
				ConstructTextBlock(AssetData->AssetClassPath.GetAssetName().ToString(),GetEmbossedText())
			]
			
			

			//third slot for asset name
			+SHorizontalBox::Slot()
			.FillWidth(0.9f)
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Fill)
			[
				ConstructTextBlock(AssetData->AssetName.ToString(),GetEmbossedText(12.f))
			]
			
			//fourth slot for asset package path
			+SHorizontalBox::Slot()
			.FillWidth(1.1f)
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Fill)
			[
				ConstructTextBlock(AssetData->PackageName.ToString(),GetEmbossedText())
			]
			
			//fifth slot for Button
			+SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			[
				ConstructDeleteButton("Delete", AssetData)
			]
		];
}

TSharedRef<SCheckBox> SAdvancedDeletionTab::ConstructCheckBox(const TSharedPtr<FAssetData>& AssetData)
{
	TSharedRef<SCheckBox> CheckBox{
		SNew(SCheckBox)
		.Type(ESlateCheckBoxType::CheckBox)
		.Visibility(EVisibility::Visible)
		.OnCheckStateChanged(this,&SAdvancedDeletionTab::OnCheckBoxStateChanged,AssetData)
	};
	CheckBoxes.Add(CheckBox);
	return CheckBox;	
}

TSharedRef<STextBlock> SAdvancedDeletionTab::ConstructTextBlock(const FString& Text, FSlateFontInfo Font)
{
	return 
		SNew(STextBlock)
		.Text(FText::FromString(Text))
		.Font(Font)
		.Justification(ETextJustify::Center)
		.ColorAndOpacity(FColor::White);
}

TSharedRef<SButton> SAdvancedDeletionTab::ConstructDeleteButton(const FString& Text,const TSharedPtr<FAssetData>& AssetData)
{
	return 
		SNew(SButton)
		.Text(FText::FromString(Text))
		.OnClicked(this,&SAdvancedDeletionTab::OnDeleteButtonClicked,AssetData);
}

void SAdvancedDeletionTab::OnCheckBoxStateChanged(ECheckBoxState NewState, TSharedPtr<FAssetData> AssetData)
{
	switch (NewState) {
	case ECheckBoxState::Unchecked:
		if (AssetDatasToList.Contains(AssetData))
		{
			AssetDatasToDelete.Remove(AssetData);
			DebugHeader::Print(AssetData->AssetName.ToString()+"Unchecked",FColor::Green);
		}
		break;
	case ECheckBoxState::Checked:
		AssetDatasToDelete.AddUnique(AssetData);
		DebugHeader::Print(AssetData->AssetName.ToString()+"checked",FColor::Red);
		break;
	case ECheckBoxState::Undetermined:
		break;
	}
}

void SAdvancedDeletionTab::OnRowMouseButtonClicked(TSharedPtr<FAssetData> AssetData)
{
	FModuleManager::Get().LoadModuleChecked<FSuperManagerModule>("SuperManager").
	SyncCBToSelectedAsset(AssetData);
}

FReply SAdvancedDeletionTab::OnDeleteButtonClicked(TSharedPtr<FAssetData> AssetData)
{
	bool bDeleteAsset{
		FModuleManager::Get().LoadModuleChecked<FSuperManagerModule>("SuperManager").
	DeleteSingleAssetOnAdvancedDeletionTab(*AssetData.Get())
	};
	
	if (bDeleteAsset)
	{
		if (AssetDatasToList.Contains(AssetData))
		{
			StoredAssetDatas.Remove(AssetData);
			AssetDatasToList.Remove(AssetData);
			if (AssetDatasToDelete.Contains(AssetData))
			{
				AssetDatasToDelete.Remove(AssetData);
			}
			ListView->RequestListRefresh();
		}
	}
	return FReply::Handled();
}



#pragma endregion 

#pragma region RowForButton 

TSharedRef<SButton> SAdvancedDeletionTab::ConstructDeleteAllButton(const FString& Text,
	const TSharedPtr<FAssetData>& AssetData)
{
	TSharedRef<SButton> DeleteAllButton{
		SNew(SButton)
		.ContentPadding(FMargin(5.f))
		.OnClicked(this,&SAdvancedDeletionTab::OnDeleteAllButtonClicked)
	};
	DeleteAllButton->SetContent(ConstructTextBlock(Text,GetEmbossedText(15.f)));
	return DeleteAllButton;
}

TSharedRef<SButton> SAdvancedDeletionTab::ConstructSelectAllButton(const FString& Text,
	const TSharedPtr<FAssetData>& AssetData)
{
	TSharedRef<SButton> SelectAllButton{
		SNew(SButton)
		.ContentPadding(FMargin(5.f))
		.OnClicked(this,&SAdvancedDeletionTab::OnSelectAllButtonClicked)
	};
	SelectAllButton->SetContent(ConstructTextBlock(Text,GetEmbossedText(15.f)));
	return SelectAllButton;
}

TSharedRef<SButton> SAdvancedDeletionTab::ConstructCancelSelectAllButton(const FString& Text,
	const TSharedPtr<FAssetData>& AssetData)
{
	TSharedRef<SButton> CancelSelectAllButton{
		SNew(SButton)
		.ContentPadding(FMargin(5.f))
		.OnClicked(this,&SAdvancedDeletionTab::OnCancelSelectAllButtonClicked)
	};
	CancelSelectAllButton->SetContent(ConstructTextBlock(Text,GetEmbossedText(15.f)));
	return CancelSelectAllButton;
}

FReply SAdvancedDeletionTab::OnDeleteAllButtonClicked()
{
	if (AssetDatasToDelete.Num()==0)
	{
		DebugHeader::ShowMsgDialog(EAppMsgType::Ok,"No AssetData Selected");
		return FReply::Handled();
	}
	TArray<FAssetData> AssetDatas;
	for (TSharedPtr<FAssetData> AssetDataToDelete : AssetDatasToDelete)
	{
		AssetDatas.Add(*AssetDataToDelete.Get());
	}
	if (FModuleManager::Get().LoadModuleChecked<FSuperManagerModule>("SuperManager").
	DeleteAssetsOnAdvancedDeletionTab(AssetDatas))
	{
		TArray<TSharedPtr<FAssetData>> DeleteAssetDataResult;
		for (TSharedPtr<FAssetData> AssetDataToDelete : AssetDatasToDelete)
		{
			if (AssetDatasToList.Contains(AssetDataToDelete))
			{
				StoredAssetDatas.Remove(AssetDataToDelete);
				AssetDatasToList.Remove(AssetDataToDelete);
				DeleteAssetDataResult.Add(AssetDataToDelete);
			}
		}
		AssetDatasToDelete.RemoveAll([&DeleteAssetDataResult](const TSharedPtr<FAssetData>& AssetData)
			{return DeleteAssetDataResult.Contains(AssetData);});
	}
	ListView->RequestListRefresh();
	return FReply::Handled();
}

FReply SAdvancedDeletionTab::OnSelectAllButtonClicked()
{
	if (CheckBoxes.Num()==0){return FReply::Handled();}
	for (TSharedRef<SCheckBox>& CheckBox : CheckBoxes)
	{
		if (!CheckBox->IsChecked())
		{
			CheckBox->ToggleCheckedState();
		}
	}
	;return FReply::Handled();
}

FReply SAdvancedDeletionTab::OnCancelSelectAllButtonClicked()
{
	if (CheckBoxes.Num()==0){return FReply::Handled();}
	for (TSharedRef<SCheckBox>& CheckBox : CheckBoxes)
	{
		if (CheckBox->IsChecked())
		{
			CheckBox->ToggleCheckedState();
		}
	}
	return FReply::Handled();
}

#pragma endregion 

FSlateFontInfo SAdvancedDeletionTab::GetEmbossedText(float TextSize)
{
	FSlateFontInfo FontInfo = FCoreStyle::Get().GetFontStyle(FName("EmbossedText"));
	FontInfo.Size = TextSize;
	return FontInfo;
}

