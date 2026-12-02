#pragma once

class SAdvancedDeletionTab : public SCompoundWidget
{
	SLATE_BEGIN_ARGS(SAdvancedDeletionTab)
		{
		}

		SLATE_ARGUMENT(TArray<TSharedPtr<FAssetData>>, AssetDataList)

	SLATE_END_ARGS()

public:
	void Construct(const FArguments& InArgs);

	TArray<TSharedPtr<FAssetData>> StoredAssetDatas;
	TArray<TSharedPtr<FAssetData>> AssetDatasToList;

	TSharedRef<STextBlock> ConstructTextBlock(const FString& Text, FSlateFontInfo Font);
#pragma region RowForComboBox
	TSharedRef<SComboBox<TSharedPtr<FString>>> ConstructComboBox();

	TArray<TSharedPtr<FString>> ItemsSources;

	//content actually display
	TSharedPtr<STextBlock> TextBlock;

	//just generate drop-down options content 
	TSharedRef<SWidget> OnGenerateOptionContent(TSharedPtr<FString> SourceItem);

	//click to change what to display by change the value of "TextBlock" 
	void OnSectionContentChanged(TSharedPtr<FString> SelectedOption, ESelectInfo::Type SelectInfo);
#pragma endregion

#pragma region  RowsForListView

	TSharedRef<ITableRow> OnRowGenerated(TSharedPtr<FAssetData> AssetData,
	                                     const TSharedRef<STableViewBase>& OwnerTable);

	TSharedRef<SListView<TSharedPtr<FAssetData>>> ConstructListView();
	TSharedPtr<SListView<TSharedPtr<FAssetData>>> ListView;
	TSharedRef<SCheckBox> ConstructCheckBox(const TSharedPtr<FAssetData>& AssetData);

	TSharedRef<SButton> ConstructDeleteButton(const FString& Text, const TSharedPtr<FAssetData>& AssetData);

	void OnCheckBoxStateChanged(ECheckBoxState NewState, TSharedPtr<FAssetData> AssetData);
	void OnRowMouseButtonClicked(TSharedPtr<FAssetData> AssetData);
	FReply OnDeleteButtonClicked(TSharedPtr<FAssetData> AssetData);

#pragma endregion

#pragma region RowForButton
	TSharedRef<SButton>
	ConstructDeleteAllButton(const FString& Text, const TSharedPtr<FAssetData>& AssetData = nullptr);
	TSharedRef<SButton>
	ConstructSelectAllButton(const FString& Text, const TSharedPtr<FAssetData>& AssetData = nullptr);
	TSharedRef<SButton> ConstructCancelSelectAllButton(const FString& Text,
	                                                   const TSharedPtr<FAssetData>& AssetData = nullptr);


	FReply OnDeleteAllButtonClicked();
	FReply OnSelectAllButtonClicked();
	FReply OnCancelSelectAllButtonClicked();

private:
	TArray<TSharedPtr<FAssetData>> AssetDatasToDelete;
	TArray<TSharedRef<SCheckBox>> CheckBoxes;
#pragma endregion

	FSlateFontInfo GetEmbossedText(float TextSize = 10.f);
};
